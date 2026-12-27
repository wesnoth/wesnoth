/*
	Copyright (C) 2006 - 2025
	by Karol Nowak <grzywacz@sul.uni.lodz.pl>
	Part of the Battle for Wesnoth Project https://www.wesnoth.org/

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY.

	See the COPYING file for more details.
*/

#include "display.hpp"
#include "random.hpp"
#include "serialization/chrono.hpp"
#include "sound.hpp"
#include "soundsource.hpp"

#include <cmath>

namespace soundsource {

using namespace std::chrono_literals;
const unsigned DEFAULT_CHANCE           = 100;
const auto DEFAULT_DELAY                = 1000ms;

unsigned int positional_source::last_id = 0;

manager::manager(const display& disp)
	: observer()
	, sources_()
	, disp_(disp)
{
	disp_.scroll_event().attach_handler(this);
	update_positions();
}

manager::~manager()
{
	sources_.clear();
}

void manager::handle_generic_event(const std::string &event_name)
{
	if(event_name == "scrolled")
		update_positions();
}

void manager::add(const sourcespec &spec)
{
	sources_[spec.id()].reset(new positional_source(spec));
}

sourcespec manager::get(const std::string &id)
{
	config cfg;
	positional_source_iterator it = sources_.find(id);
	if(it != sources_.end()) {
		it->second->write_config(cfg);
		cfg["id"] = id;
	}
	return cfg;
}

void manager::remove(const std::string &id)
{
	positional_source_iterator it;

	if((it = sources_.find(id)) == sources_.end())
		return;
	else {
		sources_.erase(it);
	}
}

void manager::clear()
{
	sources_.clear();
}

bool manager::contains(const std::string& id)
{
	return sources_.find(id) != sources_.end();
}

void manager::update()
{
	auto time = std::chrono::steady_clock::now();

	for(const auto& [source_id, source] : sources_) {
		source->update(time, disp_);
	}
}

void manager::update_positions()
{
	auto time = std::chrono::steady_clock::now();

	for(const auto& [source_id, source] : sources_) {
		source->update_positions(time, disp_);
	}
}

void manager::write_sourcespecs(config& cfg) const
{
	for(const auto& [source_id, source] : sources_) {
		assert(source);

		config& child = cfg.add_child("sound_source");
		child["id"] = source_id;
		source->write_config(child);
	}
}

positional_source::positional_source(const sourcespec& spec)
	: last_played_()
	, next_roll_()
	, min_delay_(spec.minimum_delay())
	, chance_(spec.chance())
	, loops_(spec.loops())
	, id_(last_id++)
	, range_(spec.full_range())
	, faderange_(spec.fade_range())
	, check_fogged_(spec.check_fogged())
	, check_shrouded_(spec.check_shrouded())
	, files_(spec.files())
	, locations_(spec.get_locations())
{
	assert(range_ >= 0);
	assert(faderange_ >= 0);
}

positional_source::~positional_source()
{
	sound::stop_sound(id_);
}

bool positional_source::is_global() const
{
	return locations_.empty();
}

void positional_source::update(const std::chrono::steady_clock::time_point& time, const display &disp)
{
	// Endless loops play whenever they are in range, so delay and chance don't apply.
	const bool endless = loops_ < 0;

	if((!endless && (time - last_played_ < min_delay_ || time < next_roll_)) || sound::is_sound_playing(id_))
		return;

	if(endless || randomness::rng::default_instance().get_random_int(1, 100) <= chance_) {
		last_played_ = time;

		// If no locations have been specified, treat the source as if
		// it was present everywhere on the map
		if(locations_.empty()) {
			sound::play_sound_positioned(files_, loops_, 0, id_);	// max volume
			return;
		}

		int distance_volume = sound::distance_silent;
		for(const map_location& l : locations_) {
			int v = calculate_volume(l, disp);
			if(v < distance_volume) {
				distance_volume = v;
			}
		}

		if(distance_volume >= sound::distance_silent)
			return;

		sound::play_sound_positioned(files_, loops_, distance_volume, id_);
	} else {
		next_roll_ = time + 1s;
	}
}

void positional_source::update_positions(const std::chrono::steady_clock::time_point& time, const display &disp)
{
	if(is_global()) {
		return;
	}

	int distance_volume = sound::distance_silent;
	for(const map_location& loc : locations_) {
		int v = calculate_volume(loc, disp);
		if(v < distance_volume) {
			distance_volume = v;
		}
	}

	if(sound::is_sound_playing(id_)) {
		sound::reposition_sound(id_, distance_volume);
	} else {
		update(time, disp);
	}
}

int positional_source::calculate_volume(const map_location &loc, const display &disp)
{
	assert(range_ >= 0);
	assert(faderange_ >= 0);

	if((check_shrouded_ && disp.shrouded(loc)) || (check_fogged_ && disp.fogged(loc)))
		return sound::distance_silent;

	// Measure in fractions of a hex, so the volume changes smoothly while scrolling.
	const rect area = disp.map_area();
	const point source = disp.get_location(loc);
	const double half_hex = disp.hex_size() / 2.0;
	const double dx = (source.x + half_hex - area.x - area.w / 2.0) / disp.hex_width();
	const double dy = (source.y + half_hex - area.y - area.h / 2.0) / disp.hex_size();
	const double distance = std::hypot(dx, dy);

	if(distance <= range_) {
		return 0;
	}

	if(faderange_ == 0) {
		return sound::distance_silent;
	}

	return static_cast<int>((((distance - range_)
			/ static_cast<double>(faderange_)) * sound::distance_silent));
}

void positional_source::write_config(config& cfg) const
{
	cfg["sounds"] = files_;
	cfg["delay"] = min_delay_;
	cfg["chance"] = chance_;
	cfg["check_fogged"] = check_fogged_;
	cfg["check_shrouded"] = check_shrouded_;
	cfg["loop"] = loops_;
	cfg["full_range"] = range_;
	cfg["fade_range"] = faderange_;
	write_locations(locations_, cfg);
}

void sourcespec::write(config& cfg) const
{
	cfg["id"] = id_;
	cfg["sounds"] = files_;
	cfg["delay"] = min_delay_;
	cfg["chance"] = chance_;
	cfg["check_fogged"] = check_fogged_;
	cfg["check_shrouded"] = check_shrouded_;
	cfg["loop"] = loops_;
	cfg["full_range"] = range_;
	cfg["fade_range"] = faderange_;
	write_locations(locations_, cfg);
}

sourcespec::sourcespec(const config& cfg)
	: id_(cfg["id"])
	, files_(cfg["sounds"])
	, min_delay_(chrono::parse_duration(cfg["delay"], DEFAULT_DELAY))
	, chance_(cfg["chance"].to_int(DEFAULT_CHANCE))
	, loops_(cfg["loop"].to_int())
	, range_(cfg["full_range"].to_int(3))
	, faderange_(cfg["fade_range"].to_int(14))
	, check_fogged_(cfg["check_fogged"].to_bool(true))
	, check_shrouded_(cfg["check_shrouded"].to_bool(true))
	, locations_(read_locations(cfg))
{
}

} // namespace soundsource

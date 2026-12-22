/*
	Copyright (C) 2026
	Part of the Battle for Wesnoth Project https://www.wesnoth.org/

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY.

	See the COPYING file for more details.
*/

#define GETTEXT_DOMAIN "wesnoth-test"

#include <boost/test/unit_test.hpp>

#include "config.hpp"
#include "sound.hpp"
#include "sound_music_track.hpp"

#include <string>
#include <vector>

namespace
{
/**
 * Fills the playlist with the given tracks and starts it, without touching
 * the audio device: choose_track() and track_ok() only update bookkeeping,
 * actual playback happens later in music_thinker::process().
 *
 * The tests run with game_config::path set to the source tree, and with no
 * [binary_path]s the track lookup falls back to that directory, so the names
 * are given relative to it. A title is set so the .ogg files aren't opened.
 */
void set_playlist(const std::vector<std::string>& names, bool shuffle = true)
{
	bool append = false;
	for(const auto& name : names) {
		sound::play_music_config(config{
			"name", "data/core/music/" + name,
			"title", name,
			"append", append,
			"shuffle", shuffle,
		});
		append = true;
	}

	BOOST_REQUIRE_EQUAL(sound::get_num_tracks(), names.size());
	sound::commit_music_changes();
	BOOST_REQUIRE(sound::get_current_track());
}

/** Lets choose_track() pick the next track, as when the current one ends. */
std::string next_track()
{
	// play_track() with an out-of-range index calls choose_track().
	sound::play_track(sound::get_num_tracks());
	return sound::get_current_track()->id();
}

/**
 * Starts a track that is already in the playlist, as [music] with
 * append=yes and immediate=yes does. The playlist rejects the duplicate.
 */
void play_immediately(const std::string& name)
{
	sound::play_music_config(config{
		"name", "data/core/music/" + name,
		"title", name,
		"append", true,
		"immediate", true,
	});
}

const std::vector<std::string> four_tracks{"battle.ogg", "elf-land.ogg", "frantic.ogg", "heroes_rite.ogg"};
} // namespace

BOOST_AUTO_TEST_SUITE(sound_music)

/*
 * track_ok() should never pick the current track, nor the one before it
 * ("can't be repeated without 2 other pieces having played since"), so with
 * four or more shuffled tracks neither A, A nor A, B, A can happen.
 *
 * The shuffle is random, but with the history recorded correctly there is
 * always a valid candidate, so this can't fail by chance. When the history
 * is one entry behind (pushing the outgoing track instead of the chosen one)
 * it fails within the first few dozen changes.
 */
BOOST_AUTO_TEST_CASE(shuffle_does_not_repeat_recent_tracks)
{
	set_playlist(four_tracks);

	std::vector<std::string> played{sound::get_current_track()->id()};
	for(int i = 0; i < 200; ++i) {
		played.push_back(next_track());
	}

	for(std::size_t i = 1; i < played.size(); ++i) {
		BOOST_TEST_CONTEXT("track change " << i) {
			BOOST_CHECK_NE(played[i], played[i - 1]);
			if(i >= 2) {
				BOOST_CHECK_NE(played[i], played[i - 2]);
			}
		}
	}

	sound::empty_playlist();
}

/*
 * Starting a track that is already in the playlist with immediate=yes should
 * play the playlist's entry, so the playlist still knows its position: a
 * non-shuffled playlist then carries on in order from there.
 */
BOOST_AUTO_TEST_CASE(immediate_duplicate_keeps_playlist_position)
{
	set_playlist(four_tracks, false);
	sound::play_track(0);

	play_immediately("frantic.ogg");
	BOOST_CHECK_EQUAL(sound::get_num_tracks(), four_tracks.size());

	const auto index = sound::get_current_track_index();
	BOOST_REQUIRE(index);
	BOOST_CHECK_EQUAL(*index, 2u);

	BOOST_CHECK_EQUAL(next_track(), "data/core/music/heroes_rite.ogg");

	sound::empty_playlist();
}

/*
 * The current track should still be recognised after its playlist entry is
 * replaced by an equal copy, as wesnoth.music_list[i] = track does through
 * set_track(). Removing it from the playlist then lets it finish playing.
 */
BOOST_AUTO_TEST_CASE(current_track_recognised_after_set_track)
{
	set_playlist(four_tracks);
	sound::play_track(2);

	sound::set_track(2, sound::get_track(2));

	const auto index = sound::get_current_track_index();
	BOOST_REQUIRE(index);
	BOOST_CHECK_EQUAL(*index, 2u);

	sound::remove_track(2);
	BOOST_CHECK(sound::get_current_track()->play_once());

	// Don't leave a play-once track current for later tests.
	sound::play_track(0);
	sound::empty_playlist();
}

BOOST_AUTO_TEST_SUITE_END()

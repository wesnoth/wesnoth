/*
	Copyright (C) 2026 - 2026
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
#include "game_config_view.hpp"
#include "terrain/movement.hpp"
#include "terrain/type_data.hpp"

BOOST_AUTO_TEST_SUITE( terrain_movement_costs )

namespace
{
void add_terrain(config& cfg, const std::string& code, const std::string& id, const config& extra = {})
{
	config& terrain = cfg.add_child("terrain_type");
	terrain["string"] = code;
	terrain["id"] = id;
	terrain["name"] = id;
	terrain["symbol_image"] = id;
	terrain.merge_attributes(extra);
}
} // namespace

BOOST_AUTO_TEST_CASE( listed_terrains )
{
	config cfg;
	add_terrain(cfg, "Gg", "grass");
	add_terrain(cfg, "Xx", "wall");
	add_terrain(cfg, "Gs", "alias_of_grass", config{"aliasof", "Gg"});
	add_terrain(cfg, "_s", "shroud");
	add_terrain(cfg, "_f", "fog");
	add_terrain(cfg, "^_s", "fake_shroud", config{"hide_if_impassable", true});

	// terrain_type_data keeps a reference to the view
	const game_config_view view = game_config_view::wrap(cfg);
	const terrain_type_data tdata(view);

	std::set<t_translation::terrain_code> encountered;
	for(const char* code : {"Gg", "Xx", "Gs", "_s", "_f", "^_s"}) {
		encountered.insert(t_translation::read_terrain_code(code));
	}

	const auto listed = [&](int max_moves, int hidden_cost) {
		std::set<std::string> ids;
		const auto costs = get_listed_terrain_costs(tdata, encountered, max_moves,
			[&](const t_translation::terrain_code& terrain) {
				const std::string& id = tdata.get_terrain_info(terrain).id();
				return id == "grass" ? 1 : id == "fake_shroud" ? hidden_cost : 99;
			});
		for(const auto& [type, moves] : costs) {
			ids.insert(type.id());
		}
		return ids;
	};

	using ids = std::set<std::string>;

	// Impassable terrains are listed unless they ask to be hidden
	BOOST_TEST((listed(5, 99) == ids{"grass", "wall"}));
	BOOST_TEST((listed(5, 6) == ids{"grass", "wall"}));

	// hide_if_impassable has no effect when the unit can enter the terrain
	BOOST_TEST((listed(5, 5) == ids{"grass", "wall", "fake_shroud"}));
}

BOOST_AUTO_TEST_SUITE_END()

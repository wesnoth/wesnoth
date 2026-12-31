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

#include "terrain/movement.hpp"

#include "terrain/type_data.hpp"

std::vector<terrain_cost> get_listed_terrain_costs(
	const terrain_type_data& tdata,
	const std::set<t_translation::terrain_code>& terrains,
	int max_moves,
	const std::function<int(const t_translation::terrain_code&)>& movement_cost)
{
	std::vector<terrain_cost> res;

	for(const t_translation::terrain_code& terrain : terrains) {
		if(terrain == t_translation::FOGGED || terrain == t_translation::VOID_TERRAIN || t_translation::terrain_matches(terrain, t_translation::ALL_OFF_MAP)) {
			continue;
		}

		const terrain_type& info = tdata.get_terrain_info(terrain);
		if(!info.is_indivisible() || !info.is_nonnull()) {
			continue;
		}

		const int moves = movement_cost(terrain);
		if(moves > max_moves && info.hide_if_impassable()) {
			continue;
		}

		res.push_back({info, moves});
	}

	return res;
}

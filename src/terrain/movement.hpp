/*
	Copyright (C) 2018 - 2025
	by Jyrki Vesterinen <sandgtx@gmail.com>
	Part of the Battle for Wesnoth Project https://www.wesnoth.org/

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY.

	See the COPYING file for more details.
*/

#pragma once

#include "gettext.hpp"
#include "terrain/translation.hpp"
#include "tstring.hpp"

#include <functional>
#include <set>
#include <vector>

class terrain_type;
class terrain_type_data;

struct terrain_movement
{
	const t_string& name;
	int moves;

	terrain_movement(const t_string& name_, int moves_)
		: name(name_), moves(moves_)
	{}

	bool operator<(const terrain_movement& other) const
	{
		return translation::icompare(name, other.name) < 0;
	}
};

/** A terrain type together with a unit's cost to move into it. */
struct terrain_cost
{
	const terrain_type& type;
	int moves;
};

/**
 * Selects the terrains to show to the player when listing a unit's movement costs.
 *
 * Fog, shroud, off-map terrains and terrains that are aliases of others are left
 * out, as are impassable terrains which have hide_if_impassable set.
 *
 * @param tdata          The terrain database.
 * @param terrains       The terrains to choose from, usually the encountered ones.
 * @param max_moves      The unit's maximum movement points.
 * @param movement_cost  Returns the unit's movement cost for a terrain.
 */
std::vector<terrain_cost> get_listed_terrain_costs(
	const terrain_type_data& tdata,
	const std::set<t_translation::terrain_code>& terrains,
	int max_moves,
	const std::function<int(const t_translation::terrain_code&)>& movement_cost);

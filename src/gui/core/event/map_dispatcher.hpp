/*
	Copyright (C) 2026
	by Subhraman Sarkar (babaissarkar) <sbmskmm@protonmail.com>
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

#include "gui/widgets/widget.hpp"
#include "gui/auxiliary/iterator/walker.hpp"
#include "theme.hpp"

class play_controller;

namespace wb {
	class manager; // whiteboard manager
} // namespace wb

namespace gui2::event
{

class map_dispatcher : public gui2::widget {
private:
	play_controller& controller_;
	bool is_touch_;

public:
	map_dispatcher(play_controller& controller);

	bool is_at(const point& coordinate) const override;
	bool execute_hotkey(const hotkey::hotkey_command& cmd, const bool down) override;

	void mouse_motion(bool& handled, const point& p);
	void mouse_left_up(bool& handled, const point& p);
	void mouse_left_down(bool& handled, const point& p);
	void mouse_right_down(bool& handled, const point& p);
	void mouse_middle_up(bool& handled, const point& p);
	void mouse_middle_down(bool& handled, const point& p);
	void mouse_wheel(bool& handled, const point& p, const point& scroll);
	void touch_motion(bool& handled, const point& p);
	void long_touch(bool& handled, const point& p);

	bool show_menu(const theme::menu* menu, const point& loc, bool context_menu);

	void key_down(const event::ui_event event,
					bool& handled,
					const SDL_Keycode key,
					SDL_Keymod modifier);
	void key_up(const event::ui_event /*event*/,
					bool& handled,
					const SDL_Keycode key,
					SDL_Keymod /*modifier*/);

	// TODO Necessary evil because this is a widget and not a dispatcher
	// getting rid of this requires refactor dispatcher & friends to not rely on widget
	void request_reduce_width(unsigned int) override {};
	point calculate_best_size() const override { return {0,0}; };
	bool disable_click_dismiss() const override { return true; };
	iteration::walker_ptr create_walker() override
	{
		return nullptr;
	}

};

}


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

#include "gui/core/event/map_dispatcher.hpp"
#include "SDL3/SDL_keycode.h"
#include "gui/core/event/handler.hpp"
#include "gui/widgets/settings.hpp"
#include "hotkey/hotkey_command.hpp"
#include "play_controller.hpp"
#include "resources.hpp"
#include "sdl/input.hpp"
#include "units/unit.hpp"
#include "video.hpp"
#include "whiteboard/manager.hpp"

namespace gui2
{

namespace event
{

namespace
{
	bool is_touch = false;
}

map_dispatcher::map_dispatcher(play_controller& controller)
	: controller_(controller)
{
	// Mouse handling

	// Note: If an hotkey is assigned to the same event as the signals,
	// then the hotkey is executed first. If it returns false, only then the
	// builtin handler is executed.
	connect_signal<SDL_MOUSE_MOTION>(std::bind(
		&map_dispatcher::mouse_motion, this, std::placeholders::_3, std::placeholders::_5));

	connect_signal<SDL_LEFT_BUTTON_UP>(std::bind(
		&map_dispatcher::mouse_left_up, this, std::placeholders::_3, std::placeholders::_5));
	connect_signal<SDL_LEFT_BUTTON_DOWN>(std::bind(
		&map_dispatcher::mouse_left_down, this, std::placeholders::_3, std::placeholders::_5));

	connect_signal<SDL_RIGHT_BUTTON_DOWN>(std::bind(
		&map_dispatcher::mouse_right_down, this, std::placeholders::_3, std::placeholders::_5));

	connect_signal<SDL_MIDDLE_BUTTON_UP>(std::bind(
		&map_dispatcher::mouse_middle_up, this, std::placeholders::_3, std::placeholders::_5));
	connect_signal<SDL_MIDDLE_BUTTON_DOWN>(std::bind(
		&map_dispatcher::mouse_middle_down, this, std::placeholders::_3, std::placeholders::_5));

	connect_signal<SDL_WHEEL_UP>(std::bind(
		&map_dispatcher::mouse_wheel, this, std::placeholders::_3, std::placeholders::_5, std::placeholders::_6));
	connect_signal<SDL_WHEEL_DOWN>(std::bind(
		&map_dispatcher::mouse_wheel, this, std::placeholders::_3, std::placeholders::_5, std::placeholders::_6));
	connect_signal<SDL_WHEEL_LEFT>(std::bind(
		&map_dispatcher::mouse_wheel, this, std::placeholders::_3, std::placeholders::_5, std::placeholders::_6));
	connect_signal<SDL_WHEEL_RIGHT>(std::bind(
		&map_dispatcher::mouse_wheel, this, std::placeholders::_3, std::placeholders::_5, std::placeholders::_6));

	connect_signal<SDL_LONG_TOUCH>(std::bind(
		&map_dispatcher::long_touch, this, std::placeholders::_3, std::placeholders::_5));

	// Mouse Hotkeys
	register_hotkey(hotkey::HOTKEY_SELECT_AND_ACTION, [this](auto&&...) {
		auto& mhandler = controller_.get_mouse_handler_base();
		if (mhandler.get_last_hex().valid()) {
			mhandler.select_or_action(controller_.is_browsing());
		}

		// we also want to run the mouse handler, see mouse_left_down below,
		// otherwise drag does not work.
		return false;
	});
	register_hotkey(hotkey::HOTKEY_DESELECT_HEX, [this](auto&&...) {
		auto& mhandler = controller_.get_mouse_handler_base();
		bool is_selected = mhandler.get_selected_hex().valid();
		if (is_selected) {
			mhandler.deselect_hex();
		}
		return is_selected;
	});

	// Touch drag
	connect_signal<SDL_TOUCH_MOTION>(std::bind(
		&map_dispatcher::touch_motion, this, std::placeholders::_3, std::placeholders::_5));

	// Touch hotkey
	register_hotkey(hotkey::HOTKEY_TOUCH_HEX, [this](auto&&...) {
		auto& mhandler = controller_.get_mouse_handler_base();
		map_location loc = display::get_singleton()->mouseover_hex();
		if (loc.valid()) {
			mhandler.touch_action(loc, controller_.is_browsing());
		}

		// FIXME since touch and mouse events are mixed, and the mouse handler
		// doesn't have full sdl event details, we need this for now for touch detection
		is_touch = true;

		// we also want to run the mouse handler, see mouse_left_down below,
		// otherwise drag does not work.
		return false;
	});

	// Keyboard special keys
	connect_signal<event::SDL_KEY_DOWN>(std::bind(
		&map_dispatcher::key_down, this, std::placeholders::_2, std::placeholders::_3, std::placeholders::_5, std::placeholders::_6));
}

bool map_dispatcher::execute_hotkey(const hotkey::hotkey_command& cmd, const bool down)
{
	// Local hotkey
	if(down && dispatcher::execute_hotkey(cmd, down)) {
		return true;
	}

	const hotkey::HOTKEY_COMMAND id = cmd.command;

	// these hotkeys have fallback hardcoded mouse handlers, so return false to let the
	// handler do its work.
	if(id == hotkey::HOTKEY_SELECT_AND_ACTION || id == hotkey::HOTKEY_DESELECT_HEX || id == hotkey::HOTKEY_TOUCH_HEX) return false;

	// If no local hotkey, try controller's hotkey executor
	hotkey::command_executor* cmd_exec = controller_.get_hotkey_command_executor();

	if(!cmd_exec) {
		return false;
	}

	hotkey::ui_command ui_cmd(cmd);
	if(cmd_exec->can_execute_command(ui_cmd)) {
		// we are assuming when the key is not pressed, it's released
		// this suffices for the present usecase, ie., scroll by arrow keys
		return cmd_exec->do_execute_command(ui_cmd, down, !down);
	} else {
		return false;
	}
}

void map_dispatcher::mouse_motion(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	mhandler.mouse_motion(p.x, p.y, controller_.is_browsing());

	handled = true;
}

void map_dispatcher::touch_motion(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	mhandler.touch_motion(p.x, p.y, controller_.is_browsing());

	handled = true;
}

void map_dispatcher::mouse_left_up(
	bool& handled,
	const point& p)
{
	// Top panel menu
	const theme::menu* const m = display::get_singleton()->menu_pressed(p);
	if(m != nullptr) {
		const rect& menu_loc = m->location(video::game_canvas());
		if(show_menu(m, { menu_loc.x + 1, menu_loc.y + menu_loc.h + 1 }, false)) {
			handled = true;
			return;
		}
	}

	auto& mhandler = controller_.get_mouse_handler_base();
	map_location loc = display::get_singleton()->hex_clicked_on(p.x, p.y);
	mhandler.mouse_update(controller_.is_browsing(), loc);

	is_touch = false;
	mhandler.clear_dragging(p.x, p.y, controller_.is_browsing());
	mhandler.left_mouse_up(p.x, p.y, controller_.is_browsing());
	mhandler.clear_drag_from_hex();
	handled = true;
}

void map_dispatcher::mouse_left_down(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	map_location loc = display::get_singleton()->hex_clicked_on(p.x, p.y);
	mhandler.mouse_update(controller_.is_browsing(), loc);

	mhandler.cancel_dragging();
	if(is_touch) {
		mhandler.init_dragging_touch();
	} else {
		mhandler.init_dragging_left();
	}
	mhandler.left_click(p.x, p.y, controller_.is_browsing());
	handled = true;
}

void map_dispatcher::mouse_right_down(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	map_location loc = display::get_singleton()->hex_clicked_on(p.x, p.y);
	mhandler.mouse_update(controller_.is_browsing(), loc);

	auto* menu = display::get_singleton()->get_theme().context_menu();

	handled = show_menu(menu, p, true);
}

void map_dispatcher::mouse_middle_up(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	map_location loc = display::get_singleton()->hex_clicked_on(p.x, p.y);
	mhandler.mouse_update(controller_.is_browsing(), loc);

	mhandler.middle_mouse_up(p.x, p.y);
	handled = true;
}

void map_dispatcher::mouse_middle_down(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	map_location loc = display::get_singleton()->hex_clicked_on(p.x, p.y);
	mhandler.mouse_update(controller_.is_browsing(), loc);

	mhandler.middle_mouse_down(p.x, p.y);
	handled = true;
}

void map_dispatcher::mouse_wheel(
	bool& handled,
	const point& /*p*/,
	const point& scroll)
{
	auto& mhandler = controller_.get_mouse_handler_base();
	// SDL and wesnoth vertical scroll directions are opposite, hence -scroll.y.
	mhandler.mouse_wheel(scroll.x, -scroll.y, controller_.is_browsing());

	handled = true;
}

static int drag_threshold()
{
	// Function uses window resolution as an estimate of users perception of distance
	// Tune this variable if necessary:
	const unsigned threshold_1080p = 14; // threshold number of pixels for 1080p
	double screen_diagonal = std::hypot(settings::screen_width, settings::screen_height);
	const double scale_factor = threshold_1080p / std::hypot(1080,1920);
	return static_cast<int>(screen_diagonal * scale_factor);
}

void map_dispatcher::long_touch(
	bool& handled,
	const point& p)
{
	auto& mhandler = controller_.get_mouse_handler_base();

	if(!mhandler.dragging_started()) {
		float x_now;
	 	float y_now;
	 	sdl::get_mouse_state(&x_now, &y_now);

		int dx = p.x - x_now;
		int dy = p.y - y_now;
		int threshold = drag_threshold();
		bool yes_actually_dragging = dx * dx + dy * dy >= threshold * threshold;

	 	if(!yes_actually_dragging) {
			mouse_right_down(handled, p);
		}
	}
}

bool map_dispatcher::show_menu(const theme::menu* menu, const point& loc, bool context_menu)
{
	hotkey::command_executor* cmd_exec = controller_.get_hotkey_command_executor();
	if(!menu || !cmd_exec) {
		return false;
	}

	// context menus cannot appear outside map area,
	if(context_menu && !(display::get_singleton()->map_area().contains(loc))) {
		return false;
	}

	// TODO: should be migrated to gui2. command_executor shouldn't have menu expansion as responsibility.
	cmd_exec->show_menu(menu->items(), loc, context_menu);
	return true;
}

void map_dispatcher::key_down(const event::ui_event /*event*/,
										 bool& handled,
										 const SDL_Keycode key,
										 SDL_Keymod /*modifier*/)
{
	if(key == SDLK_ESCAPE || key == SDLK_AC_BACK) {
		controller_.get_hotkey_command_executor()->execute_quit_command();
		handled = true;
	} else if(key == SDLK_TAB) {
		controller_.get_whiteboard()->set_invert_behavior(true);
		handled = true;
	}
}

void map_dispatcher::key_up(const event::ui_event /*event*/,
										 bool& handled,
										 const SDL_Keycode key,
										 SDL_Keymod /*modifier*/)
{
	// TODO this depends on SDLK_1 to SDLK_9 being consecutive unsigned ints.
	// same for SDLK_KP_*. If SDL ever changes this, this will need update.
	if((key >= SDLK_1 && key <= SDLK_9) || (key >= SDLK_KP_1 && key <= SDLK_KP_9)) {
		const int new_path_turns = key <= SDLK_9 ? key - SDLK_1 : key - SDLK_KP_1;

		auto& mhandler = controller_.get_mouse_handler_base();

		if(new_path_turns != mhandler.get_path_turns()) {
			mhandler.set_path_turns(new_path_turns);
			const unit_map::iterator u = mhandler.selected_unit();

			if(u.valid()) {
				// if it's not the unit's turn, we reset its moves
				unit_movement_resetter move_reset(*u, u->side() != controller_.current_side());

				game_display& gui = controller_.get_display();

				mhandler.set_current_paths(pathfind::paths(
					*u, false, true, gui.viewing_team(), mhandler.get_path_turns()));

				gui.highlight_reach(mhandler.current_paths());
			} else {
				mhandler.select_hex(mhandler.get_selected_hex(), false, false, false);
			}
		}

		handled = true;
	} else if(key == SDLK_TAB) {
		CKey keys;
		if(!keys[SDLK_TAB]) {
			controller_.get_whiteboard()->set_invert_behavior(false);
		}

		handled = true;
	}
}

bool map_dispatcher::is_at(const point& /*coordinate*/) const
{
	return true;
}

}

}

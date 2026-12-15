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

#pragma once

// Use function like macro to get an error if the include is missing
#define WESNOTH_PLATFORM(x) (WESNOTH_PLATFORM_PRIVATE_##x)

#if defined(__APPLE__)
#include <TargetConditionals.h>
#define WESNOTH_PLATFORM_PRIVATE_APPLE 1
#define WESNOTH_PLATFORM_PRIVATE_IOS TARGET_OS_IPHONE
#define WESNOTH_PLATFORM_PRIVATE_MACOS TARGET_OS_OSX
#else
#define WESNOTH_PLATFORM_PRIVATE_APPLE 0
#define WESNOTH_PLATFORM_PRIVATE_IOS 0
#define WESNOTH_PLATFORM_PRIVATE_MACOS 0
#endif

#ifdef __ANDROID__
#define WESNOTH_PLATFORM_PRIVATE_ANDROID 1
#else
#define WESNOTH_PLATFORM_PRIVATE_ANDROID 0
#endif

#define WESNOTH_PLATFORM_PRIVATE_MOBILE (WESNOTH_PLATFORM_PRIVATE_IOS || WESNOTH_PLATFORM_PRIVATE_ANDROID)

#define WESNOTH_PLATFORM_PRIVATE_DESKTOP (!WESNOTH_PLATFORM_PRIVATE_MOBILE)

/*
BStone: Unofficial source port of Blake Stone: Aliens of Gold and Blake Stone: Planet Strike
Copyright (c) 2013-2024 Boris I. Bendovsky (bibendovsky@hotmail.com) and Contributors
SPDX-License-Identifier: MIT
*/

#ifndef BSTONE_SYS_DISPLAY_MODE_INCLUDED
#define BSTONE_SYS_DISPLAY_MODE_INCLUDED

// Display mode

namespace bstone::sys {

// Width and height are in window coordinates, the unit every window API
// takes; multiply by the density for the size in pixels. On a high-density
// display SDL lists a mode in both forms, so a mode is only comparable to
// another once the density is accounted for.
struct DisplayMode
{
	int width;
	int height;
	float pixel_density = 1.0F;
	float refresh_rate;
};

} // namespace bstone::sys

#endif // BSTONE_SYS_DISPLAY_MODE_INCLUDED

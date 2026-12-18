/* ScummVM - Graphic Adventure Engine
 *
 * ScummVM is the legal property of its developers, whose names
 * are too numerous to list here. Please refer to the COPYRIGHT
 * file distributed with this source distribution.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */


#include <cxxtest/TestSuite.h>
#include "graphics/dedither.h"

class IndexedDeditherTestSuite : public CxxTest::TestSuite {
public:
	void test_explicit_partners_and_opaque_ink() {
		Graphics::IndexedDedither image;
		const Graphics::PixelFormat fmt(4, 8, 8, 8, 8, 16, 8, 0, 24);
		const byte palette[] = {0, 0, 0, 200, 100, 60, 40, 80, 100, 255, 255, 255};
		const byte ink[] = {0, 3, 0, 0};
		const byte foreground[] = {0, 0, 3, 0};
		const byte scene[] = {1, 1, 3, 3, 1, 1};
		uint32 dst[6];
		TS_ASSERT(!image.enabled());
		image.create(6, 1);
		image.setPalette(palette, 0, 4);
		image.markSpan(1, 0, ink, 4, 0, 2);
		image.markSpan(1, 0, foreground, 4, 0);
		image.capture(scene, 6, 0, 0, 6, 1, true);
		image.renderRow(dst, fmt, 0, 0, 6);
		TS_ASSERT_EQUALS(dst[0], fmt.RGBToColor(200, 100, 60));
		TS_ASSERT_EQUALS(dst[1], fmt.RGBToColor(120, 90, 80));
		TS_ASSERT_EQUALS(dst[2], fmt.RGBToColor(255, 255, 255));
		TS_ASSERT_EQUALS(dst[3], fmt.RGBToColor(255, 255, 255));
		TS_ASSERT_EQUALS(dst[4], dst[1]);
		TS_ASSERT_EQUALS(dst[5], dst[0]);
	}

	void test_dirty_rect_palette_and_frame_reset() {
		Graphics::IndexedDedither image;
		const Graphics::PixelFormat fmt(4, 8, 8, 8, 8, 0, 8, 16, 24);
		const byte background[] = {0, 0};
		const byte scene[] = {255, 255, 0, 255, 255, 0};
		const byte white[] = {255, 255, 255};
		const byte green[] = {0, 200, 0};
		uint32 dst[2];
		image.create(5, 3);
		image.setPalette(white, 255, 1);
		image.markSpan(2, 2, background, 2, 0, 0);
		image.capture(scene, 3, 2, 1, 2, 2, true);
		image.renderRow(dst, fmt, 2, 2, 2);
		TS_ASSERT_EQUALS(dst[0], fmt.RGBToColor(127, 127, 127));
		image.capture(scene, 3, 2, 2, 1, 1, false);
		image.beginFrame();
		image.setPalette(green, 255, 1);
		image.renderRow(dst, fmt, 2, 2, 2);
		TS_ASSERT_EQUALS(dst[0], fmt.RGBToColor(0, 200, 0));
		TS_ASSERT_EQUALS(dst[1], fmt.RGBToColor(0, 100, 0));
		image.capture(scene, 3, 3, 2, 1, 1, true);
		image.renderRow(dst, fmt, 3, 2, 1);
		TS_ASSERT_EQUALS(dst[0], fmt.RGBToColor(0, 200, 0));
	}
};

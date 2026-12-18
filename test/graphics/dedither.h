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

	void test_16_and_32bit_outputs() {
		Graphics::IndexedDedither image;
		const Graphics::PixelFormat rgb565(2, 5, 6, 5, 0, 11, 5, 0, 0);
		const Graphics::PixelFormat rgba8888(4, 8, 8, 8, 8, 24, 16, 8, 0);
		const byte palette[] = {0, 0, 0, 255, 255, 255, 248, 252, 248};
		const byte background[] = {0, 0};
		const byte scene[] = {1, 2};
		uint16 dst16[3] = {0xbeef, 0xbeef, 0xbeef};
		uint32 dst32[3] = {0xdeadbeef, 0xdeadbeef, 0xdeadbeef};
		image.create(2, 1);
		image.setPalette(palette, 0, 3);
		image.markSpan(0, 0, background, 2, 0, 0);
		image.capture(scene, 2, 0, 0, 2, 1, true);
		image.renderRow(dst16, rgb565, 0, 0, 2);
		image.renderRow(dst32, rgba8888, 0, 0, 2);
		TS_ASSERT_EQUALS(dst16[0], rgb565.RGBToColor(127, 127, 127));
		TS_ASSERT_EQUALS(dst16[1], rgb565.RGBToColor(124, 126, 124));
		TS_ASSERT_EQUALS(dst16[2], 0xbeef);
		TS_ASSERT_EQUALS(dst32[0], rgba8888.RGBToColor(127, 127, 127));
		TS_ASSERT_EQUALS(dst32[1], rgba8888.RGBToColor(124, 126, 124));
		TS_ASSERT_EQUALS(dst32[2], 0xdeadbeefU);
	}

	void test_bottom_up_source_and_recreate() {
		Graphics::IndexedDedither image;
		const Graphics::PixelFormat fmt(4, 8, 8, 8, 8, 16, 8, 0, 24);
		const byte palette[] = {0, 0, 0, 10, 20, 30, 50, 60, 70};
		const byte rows[] = {2, 2, 1, 1};
		uint32 dst[2];
		image.create(3, 3);
		image.setPalette(palette, 0, 3);
		// Start at the last row and walk upwards, as copyRectToScreen allows.
		image.capture(rows + 2, -2, 1, 1, 2, 2, false);
		image.renderRow(dst, fmt, 1, 1, 2);
		TS_ASSERT_EQUALS(dst[0], fmt.RGBToColor(10, 20, 30));
		image.renderRow(dst, fmt, 1, 2, 2);
		TS_ASSERT_EQUALS(dst[1], fmt.RGBToColor(50, 60, 70));
		image.create(2, 1);
		TS_ASSERT(image.enabled());
		image.renderRow(dst, fmt, 0, 0, 2);
		TS_ASSERT_EQUALS(dst[0], fmt.RGBToColor(0, 0, 0));
		TS_ASSERT_EQUALS(dst[1], fmt.RGBToColor(0, 0, 0));
	}
};

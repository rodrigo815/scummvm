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

#ifndef GRAPHICS_DEDITHER_H
#define GRAPHICS_DEDITHER_H

#include "common/array.h"
#include "graphics/pixelformat.h"

namespace Graphics {

/**
 * Resolve a two-colour checkerboard before scaling. The caller must know
 * the pattern from the asset or drawing command. Never infer it from
 * neighbouring pixels in a composed image.
 *
 * For indexed scenes, store an optional second palette index for each
 * pixel. Identical indices preserve solid colours. The high byte of the
 * stored pair is the partner index, not an opacity or a reserved colour.
 */
class IndexedDedither {
public:
	void create(uint16 width, uint16 height);
	bool enabled() const { return !_pairs.empty(); }

	// A transparent sprite pixel either reveals the previous layer or
	// requests a 50% mix with the supplied colour. Opaque ink cancels it.
	void beginFrame();
	void markSpan(uint x, uint y, const byte *ink, uint width, byte transparent, int partner = -1);

	// The palette can change independently of the retained frame.
	void setPalette(const byte *rgb, uint first, uint count);
	const byte *getPalette() const { return _palette; }
	void capture(const byte *src, int pitch, uint x, uint y, uint w, uint h, bool useMask);
	// The output format must use 2 or 4 bytes per pixel.
	void renderRow(void *dst, const PixelFormat &format, uint x, uint y, uint width) const;

private:
	uint _width = 0;
	uint _height = 0;
	byte _palette[256 * 3] = {};
	Common::Array<uint16> _partners;
	Common::Array<uint16> _pairs;
};

} // End of namespace Graphics

#endif

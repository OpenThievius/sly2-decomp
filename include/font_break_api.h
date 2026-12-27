/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_FONT_BREAK_API_H
#define SLY2_FONT_BREAK_API_H

struct AFFINE2D;
struct RGBA;
struct SPRITELABEL;

extern "C" {
void AdvanceSpriteInstance(float dt, SPRITELABEL *label, int iinst, AFFINE2D *pxf, RGBA *prgbaAdd, RGBA *prgbaMul);
}

#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The screen in layout units and in the GS's field, per version (AGENTS.md "PAL source"). The game lays the screen out 640 units across and
   492.8 down (PAL 468.6); the GS draws it into a 224-line field (PAL 256). Names and values: source:sly1-decomp include/screen_to_gs.h
   (CC0-1.0), the values confirmed in Sly 2's PAL code. C and C++. */
#ifndef SLY2_SCREEN_H
#define SLY2_SCREEN_H

#define SCREEN_WIDTH 640.0f
#define SCREEN_CENTER_X 320.0f
#define GS_FIELD_WIDTH 640
#define GS_FIELD_LEFT 1728.0f
#define GS_SUBPIXELS 16.0f

#ifdef VERSION_EU
#define SCREEN_HEIGHT 468.610168f
#define SCREEN_CENTER_Y 234.305084f
#define GS_FIELD_HEIGHT 256
#define GS_FIELD_TOP 1920.0f
#define GS_LINES_PER_UNIT 0.5462963f /* 256 lines / 468.6 units */
#define GS_DISPLAY_DX 656.0f
#define GS_DISPLAY_DY 72.0f
#else
#define SCREEN_HEIGHT 492.800018f
#define SCREEN_CENTER_Y 246.400009f
#define GS_FIELD_HEIGHT 224
#define GS_FIELD_TOP 1936.0f
#define GS_LINES_PER_UNIT 0.45454547f /* 224 lines / 492.8 units */
#define GS_DISPLAY_DX 636.0f /* the GS DISPLAY registers' position of a centred picture, before the save's screen offset */
#define GS_DISPLAY_DY 50.0f
#endif

/* the field's top and bottom primitive coordinates, 12.4 fixed point */
#define GS_FIELD_TOP_SUBPIXELS ((int)(GS_FIELD_TOP * GS_SUBPIXELS))
#define GS_FIELD_BOTTOM_SUBPIXELS ((int)((GS_FIELD_TOP + GS_FIELD_HEIGHT) * GS_SUBPIXELS))

#endif

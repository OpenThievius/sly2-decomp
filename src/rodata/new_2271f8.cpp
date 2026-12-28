// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A97F0-0X2A987F, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).
#include "subtitle.h"

// data-ok: typed from DrawSubtitleTypewriter, retail's bytes at 0X2A97F0
extern const char D_002A97F0[] = "|";

// data-ok: typed from FormatSubtitleGrf (the table of the subtitle flags and the character of each), retail's bytes at 0X2A97F8
extern const GRFTABLE D_002A97F8 = {{
    {0x40, 'X'},
    {0x20, 'O'},
    {0x10, 'T'},
    {0x80, 'S'},
    {0x800, '!'},
    {0x100, '_'},
    {0x1000, '^'},
    {0x4000, 'v'},
    {0x8000, '<'},
    {0x2000, '>'},
    {0x4, 'L'},
    {0x1, 'l'},
    {0x200, '('},
    {0x8, 'R'},
    {0x2, 'r'},
    {0x400, ')'},
}};

// data-ok: typed from FormatSubtitleGrf, retail's bytes at 0X2A9878
extern const char D_002A9878[] = "&2%c&.";

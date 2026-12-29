// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2BE080-0X2BE338 (piece data/emitter-font), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "types.h"
#include "fontf.h"
#include "cmpeg.h"

extern const STATICFONT D_0029A790, D_002A28D0;
extern const MOVIE D_002A3268[22];
extern s32 D_002BDED0[9][12];

// data-ok: typed from LabelFromEpselMode (a row per episode: nine rows of twelve ints of D_002BDED0), retail's bytes at 0X2BE080
s32 *g_aalabelEpselMode[10] = {D_002BDED0[0], D_002BDED0[1], D_002BDED0[2], D_002BDED0[3], D_002BDED0[4], D_002BDED0[5], D_002BDED0[6], D_002BDED0[7], D_002BDED0[8], 0};

// data-ok: retail's bytes at 0X2BE0A8
unsigned int D_002BE0A8[4] = {0x58b, 0x58c, 0xffffffff, 0};

// data-ok: retail's bytes at 0X2BE0B8
unsigned int D_002BE0B8[4] = {0x58d, 0x58e, 0x58f, 0};

// data-ok: retail's bytes at 0X2BE0C8
unsigned int D_002BE0C8[4] = {0x590, 0x591, 0x592, 0};

// data-ok: retail's bytes at 0X2BE0D8
unsigned int D_002BE0D8[4] = {0x593, 0x594, 0x595, 0};

// data-ok: retail's bytes at 0X2BE0E8
unsigned int D_002BE0E8[4] = {0x596, 0x597, 0x598, 0};

// data-ok: retail's bytes at 0X2BE0F8
unsigned int D_002BE0F8[4] = {0x599, 0x59a, 0x59b, 0};

// data-ok: retail's bytes at 0X2BE108
unsigned int D_002BE108[4] = {0x59c, 0x59d, 0x59e, 0};

// data-ok: retail's bytes at 0X2BE118
unsigned int D_002BE118[4] = {0x59f, 0x5a0, 0x5a1, 0};

// data-ok: retail's bytes at 0X2BE128
unsigned int D_002BE128[4] = {0x5a2, 0x5a3, 0x5a4, 0};

// data-ok: retail's bytes at 0X2BE138
unsigned int D_002BE138[4] = {0x5a5, 0x5a6, 0x5a7, 0};

// data-ok: retail's bytes at 0X2BE148
unsigned int D_002BE148[4] = {0x5a8, 0x5a9, 0x5aa, 0};

// data-ok: retail's bytes at 0X2BE158
unsigned int D_002BE158[4] = {0x5ab, 0x5ac, 0x5ad, 0};

// data-ok: retail's bytes at 0X2BE168
unsigned int D_002BE168[4] = {0x5ae, 0x5af, 0x5b0, 0};

// data-ok: retail's bytes at 0X2BE178
unsigned int D_002BE178[4] = {0x5b1, 0x5b2, 0x5b3, 0};

// data-ok: retail's bytes at 0X2BE188
unsigned int D_002BE188[4] = {0x5b4, 0x5b5, 0x5b6, 0};

// data-ok: retail's bytes at 0X2BE198
unsigned int D_002BE198[4] = {0x5b7, 0x5b8, 0x5b9, 0};

// data-ok: retail's bytes at 0X2BE1A8
unsigned int D_002BE1A8[4] = {0x5ba, 0xffffffff, 0x5bb, 0};

// data-ok: retail's bytes at 0X2BE1B8
void *g_alabelEpselReplay[18] = {(void *)&D_002BE0A8, (void *)&D_002BE0B8, (void *)&D_002BE0C8, (void *)&D_002BE0D8, (void *)&D_002BE0E8, (void *)&D_002BE0F8, (void *)&D_002BE108, (void *)&D_002BE118, (void *)&D_002BE128, (void *)&D_002BE138, (void *)&D_002BE148, (void *)&D_002BE158, (void *)&D_002BE168, (void *)&D_002BE178, (void *)&D_002BE188, (void *)&D_002BE198, (void *)&D_002BE1A8, 0};

// data-ok: typed from UpdateEpsel (the replay movies: QueueMovie copies the MOVIE), retail's bytes at 0X2BE200
const MOVIE *g_apmovieEpselRow[18] = {&D_002A3268[0], &D_002A3268[1], &D_002A3268[2], &D_002A3268[3], &D_002A3268[4], &D_002A3268[5], &D_002A3268[6], &D_002A3268[7], &D_002A3268[8], &D_002A3268[9], &D_002A3268[10], &D_002A3268[11], &D_002A3268[12], &D_002A3268[13], &D_002A3268[14], &D_002A3268[15], &D_002A3268[16], 0};

// data-ok: typed from UpdateEpsel (the episode movies, 0 where an episode has none), retail's bytes at 0X2BE248
const MOVIE *g_apmovieEpisodeHint[9] = {0, &D_002A3268[17], 0, &D_002A3268[18], 0, &D_002A3268[19], 0, &D_002A3268[20], &D_002A3268[21]};

// data-ok: retail's bytes at 0X2BE26C
unsigned int D_002BE26C = 0;

// data-ok: retail's bytes at 0X2BE270
unsigned int D_002BE270[2] = {0xffffffff, 0};

// data-ok: retail's bytes at 0X2BE278
unsigned int g_amodeEpselNext[12] = {1, 2, 0xffffffff, 2, 3, 2, 5, 8, 0xffffffff, 2, 0xffffffff, 0};

// data-ok: retail's bytes at 0X2BE2A8
unsigned int g_aoidEpisodeWarp[10] = {0xffffffff, 0x531, 0x532, 0x533, 0x534, 0x535, 0x536, 0x537, 0x538, 0};

// data-ok: retail's bytes at 0X2BE2D0
unsigned int g_airowEpisodeReplay[10] = {0xffffffff, 2, 4, 6, 8, 10, 12, 14, 16, 0};

// data-ok: retail's bytes at 0X2BE2F8
unsigned int g_agadgetEpisode[10] = {0xffffffff, 33, 34, 35, 36, 37, 38, 39, 40, 0};

// data-ok: typed from InitFonts (the FONTD of each built-in font: the tails of D_0029A790 at 0x29A7A8 and D_002A28D0 at 0x2A28E8), retail's bytes at 0X2BE320
const FONTD *g_apfontd[2] = {&D_0029A790.fontd, &D_002A28D0.fontd};

// data-ok: retail's bytes at 0X2BE328
unsigned char g_achGlyphSpecial[16] = {48, 50, 0, 0, 248, 255, 255, 255, 248, 255, 255, 255, 0, 0, 0, 0};

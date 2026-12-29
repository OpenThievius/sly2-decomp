// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C0D70-0X2C0E94 (piece data/new_1c3df8_2c0d70), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void CollectDprizeCoinDirect();
extern "C" void CollectDprizeCharmDirect();

// data-ok: retail's bytes at 0X2C0D70
float D_002C0D70 = 0.1f;

// data-ok: retail's bytes at 0X2C0D74
float g_svDprizeBounceAcrossMax = 3e+02f;

// data-ok: retail's bytes at 0X2C0D78
float g_svDprizeBounceUpMax = 6e+02f;

// data-ok: retail's bytes at 0X2C0D7C
float g_sMagnetDprizeMax = 3e+02f;

// data-ok: retail's bytes at 0X2C0D80
unsigned int D_002C0D80[4] = {0x3f800000, 0x3f800000, 0, 0};

// data-ok: retail's bytes at 0X2C0D90
float D_002C0D90[4] = {1.0f, 0.0f, 0.0f, 0.0f};

#ifdef __mips__
// data-ok: retail's bytes at 0X2C0DA0
void *D_002C0DA0[28] = {(void *)0x3f547ae1, (void *)0x3f400000, (void *)0x42c80000, 0, (void *)0x3f800000, (void *)0xbf800000, 0, 0, (void *)0xbf800000, (void *)0x40000000, 0, 0, (void *)0x3f800000, (void *)0x40400000, 0, 0, 0, 0, (void *)0x3f800000, 0, (void *)0x3f800000, (void *)0xbf666666, 0, 0, (void *)0xffff0000, (void *)CollectDprizeCoinDirect, 0, 0};

// data-ok: retail's bytes at 0X2C0E10
void *D_002C0E10[28] = {(void *)0xbf333333, (void *)0x3f3851ec, (void *)0x42c80000, 0, (void *)0x3f800000, (void *)0xbf800000, 0, 0, (void *)0xbf800000, (void *)0x40000000, 0, 0, (void *)0x3f800000, (void *)0x40400000, 0, 0, 0, 0, (void *)0x3f800000, 0, (void *)0x3f800000, (void *)0xbf4ccccd, 0, 0, (void *)0xffff0000, (void *)CollectDprizeCharmDirect, 0, 0};
#else
// On a host the block is RIPHUDSPOTPARAM (include/dprize.h): its PMF (words 24 and 25) is 16 bytes there.
#include "dprize.h"
// data-ok: typed from RunEffectEndCallback (a RIPHUDSPOT parameter block: the coin's, retail's words at 0X2C0DA0, PMF {0, -1, CollectDprizeCoinDirect} at +0x60)
RIPHUDSPOTPARAM D_002C0DA0 = {{0x3f547ae1, 0x3f400000, 0x42c80000, 0, 0x3f800000, 0xbf800000, 0, 0, 0xbf800000, 0x40000000, 0, 0, 0x3f800000, 0x40400000, 0, 0, 0, 0, 0x3f800000, 0, 0x3f800000, 0xbf666666, 0, 0}, {0, -1, {(void (*)())CollectDprizeCoinDirect}}, {0, 0}};

// data-ok: typed from RunEffectEndCallback (the charm's block, retail's words at 0X2C0E10, PMF {0, -1, CollectDprizeCharmDirect} at +0x60)
RIPHUDSPOTPARAM D_002C0E10 = {{0xbf333333, 0x3f3851ec, 0x42c80000, 0, 0x3f800000, 0xbf800000, 0, 0, 0xbf800000, 0x40000000, 0, 0, 0x3f800000, 0x40400000, 0, 0, 0, 0, 0x3f800000, 0, 0x3f800000, 0xbf4ccccd, 0, 0}, {0, -1, {(void (*)())CollectDprizeCharmDirect}}, {0, 0}};
#endif

// data-ok: retail's bytes at 0X2C0E80
float D_002C0E80 = 2e+03f;

// data-ok: retail's bytes at 0X2C0E84
float D_002C0E84 = 3e+02f;

// data-ok: retail's bytes at 0X2C0E88
float D_002C0E88 = 25.0f;

// data-ok: retail's bytes at 0X2C0E8C
float D_002C0E8C = 1e+02f;

// data-ok: retail's bytes at 0X2C0E90
float D_002C0E90 = 23.0f;

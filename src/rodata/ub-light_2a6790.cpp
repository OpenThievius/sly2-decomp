// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .rodata 0X2A6790-0X2A6797 (piece rodata/ub-light), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#ifdef __mips__
// data-ok: retail's bytes at 0X2A6790
extern const struct {
    unsigned int m0;
    unsigned char m1[3];
} D_002A6790 = {
    0xffff0000,
    {128, 32, 26}
};
#else
// On a host the pointer to member function is a PMF record (include/pmf.h): {0, -1, ZapFinishFallRecovery}, 16 bytes there. Retail's last byte
// (the high byte of the function) is Splat's first byte of the next piece.
#include "pmf.h"
extern "C" void ZapFinishFallRecovery();

// data-ok: typed from ZapBeginFallRecovery (a pointer to member function, non-virtual, ZapFinishFallRecovery), retail's bytes at 0X2A6790
extern const PMF D_002A6790 = {0, -1, {ZapFinishFallRecovery}};
#endif

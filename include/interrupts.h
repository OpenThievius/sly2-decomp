/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK range's pair that masks and unmasks interrupts (the EIE bit of the COP0 status register). Both return whether interrupts
   were enabled before: DIntr turns them off (it repeats di until the bit reads 0), EIntr turns them on. Callers keep
   the first one's result to decide whether to call the second, and ignore the second's. C and C++. */
#ifndef SLY2_INTERRUPTS_H
#define SLY2_INTERRUPTS_H
#ifdef __cplusplus
extern "C" {
#endif
int DIntr(void);
int EIntr(void);
#ifdef __cplusplus
}
#endif
#endif

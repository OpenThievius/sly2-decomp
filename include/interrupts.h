/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The SDK range's pair that masks and unmasks interrupts (the EIE bit of the COP0 status register). Both return whether interrupts
   were enabled before: func_00239450 turns them off (it repeats di until the bit reads 0), func_002394A0 turns them on. Callers keep
   the first one's result to decide whether to call the second, and ignore the second's. C and C++. */
#ifndef SLY2_INTERRUPTS_H
#define SLY2_INTERRUPTS_H
#ifdef __cplusplus
extern "C" {
#endif
int func_00239450(void);
int func_002394A0(void);
#ifdef __cplusplus
}
#endif
#endif

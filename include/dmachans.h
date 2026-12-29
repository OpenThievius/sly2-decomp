/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The EE's DMA channels the game drives: StartupDma stores sceDmaGetChan's result for channels 0, 1, 2, 8 and 9 in these globals (VIF0, VIF1, GIF, fromSPR,
   toSPR). Pointers, not ints: a host holds a 64-bit address in each, and a source that read one as `int` passed half of it to the DMA send (the port's
   whole-game run, 2026-12-02). C and C++. */
#ifndef SLY2_DMACHANS_H
#define SLY2_DMACHANS_H
#include "dmachannel.h"
#ifdef __cplusplus
extern "C" {
#endif
extern DMACHANNEL *g_pdmachanVif0; /* channel 0 */
extern DMACHANNEL *g_2de594;   /* channel 1: the VIF */
extern DMACHANNEL *g_2de598;   /* channel 2: the GIF */
extern DMACHANNEL *g_2de59c;   /* channel 8 */
extern DMACHANNEL *g_2de5a0;   /* channel 9 */
#ifdef __cplusplus
}
#endif
#endif

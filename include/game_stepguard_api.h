/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_GAME_STEPGUARD_API_H
#define SLY2_GAME_STEPGUARD_API_H

extern "C" {
void SetGadgetAcquired(int gadget, int acquired);
void StartNewGame(void *pmenu);
}

#endif

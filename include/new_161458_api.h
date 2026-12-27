/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_NEW_161458_API_H
#define SLY2_NEW_161458_API_H
#include "types.h"

extern "C" {
s32 GetGameCoins(void *pgame);
}

#ifdef __cplusplus
/* Functions that several sources call. */
struct JOB;
struct TASKTOGGLE;

extern "C" {
void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
int GrfOfState(int state);
int GrfOfStates(int count, int *states);
void StopJobIfCurrent(struct JOB *pjob);
void bevy_jobs_162dd0(struct JOB *pjob);
}
#endif

#endif

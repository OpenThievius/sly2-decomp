// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "pmfarg.h"
struct RHYTHM;

/* a member function pointer as retail's read-only data holds it */
struct METHODWORDS { u64 words; } __attribute__((packed));
extern "C" {
void PostLoLoad();
void QueueSwCallback(char *, int, PMFARG, int);
extern char B_003DD490[];
extern const METHODWORDS D_002A5010; /* BindRhythmCrowd */

/* Once the level is loaded, has the rhythm game bind its crowd. */
void PostRhythmLoad(int rhythm) {
    PostLoLoad();
    QueueSwCallback(B_003DD490, rhythm, PMF_ARG(D_002A5010, D_002A5010.words), 0);
}
}

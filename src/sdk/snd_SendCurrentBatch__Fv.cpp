// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

extern "C" {
s32 sceSifCheckStatRpc(void *);
void FlushCache(s32);
void func_00231F38(void *, int);
int printf(const char *, ...);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, int, int);
extern char B_00443800[];
extern s32 *D_002C4660[];
extern s32 D_002C4668[];
extern int *D_002C4678[];
extern s32 D_002C4680;
extern s32 D_002C46B8;
extern char RO_002AA1C8[];

void snd_SendCurrentBatch__Fv(void) {

    func_00231F38(D_002C4678[D_002C4680], *D_002C4660[D_002C4680]);
    while (sceSifCheckStatRpc(B_00443800) != 0) {
        if (D_002C46B8 == 0) {
            printf(RO_002AA1C8);
        }
        FlushCache(0);
    }
    int index = D_002C4680;
    sceSifCallRpc(B_00443800, 0x4D, 1, D_002C4660[index], 0x1000 - D_002C4668[index], D_002C4678[index], (*D_002C4660[index] * 4) + 8, 0, 0);
    int next = D_002C4680 != 1;
    D_002C4680 = next;
    *D_002C4660[next] = 0;
    D_002C4668[next] = 0xFFC;
}
}

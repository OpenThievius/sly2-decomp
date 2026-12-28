/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct BASIC;
struct LO;
struct SW;

int FIsBasicDerivedFrom(struct BASIC *pbasic, int cidBase);
struct LO *PloFindSwObject_thunk(struct SW *psw, int grffso, int oid, struct LO *ploContext);
extern struct SW g_sw;

/* ResolveOidEntries: finds the object of each entry's oid in the world and keeps it as the animation (class 0x6D) or the SM (class 0x6F) */
void ResolveAnimEntryOids(struct LO *ploContext, s32 centry, struct ANIMENTRY *aentry) {
    struct ANIMENTRY *pentry;
    s32 cremaining;
    struct LO *plo;

    if (centry > 0) {
        pentry = aentry;
        cremaining = centry;
        do {
            if (pentry->oid != -1) {
                plo = PloFindSwObject_thunk(&g_sw, 4, pentry->oid, ploContext);
                if (plo != 0) {
                    if (FIsBasicDerivedFrom((struct BASIC *)plo, 0x6D) != 0) {
                        pentry->aseg = plo;
                    } else if (FIsBasicDerivedFrom((struct BASIC *)plo, 0x6F) != 0) {
                        pentry->sm = plo;
                    }
                }
            }
            cremaining -= 1;
            pentry += 1;
        } while (cremaining != 0);
    }
}

// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bis.h"
#include "lo.h"
#include "sw.h"
#include "ploarray.h"

/* classes 0x84 and 0x85 keep a flag in the first word after the LO (the draft sets it before the object loads) */
struct LOFLAGGED : LO {
    /* 0x50 */ s32 field_0x50;
};

/* The sink for the objects of a clone (vtable 0x2CBE38, slot 1 0x13FA30): a flag and the clone id. */
class CCloneSink : public CPloSink {
public:
    int grf;
    int cloneid;
    CCloneSink() { grf = -1; cloneid = -1; }
    virtual void Append(int cplo, LO **aplo);
};

extern "C" {
int FIsCidDerivedFrom(int cid, int cidBase);
int MakeCloneId(int iwl, int n);
void *PcnodeFindOrAddClonePath(void *pcnode, int c, int *acloneid);
LO *PloFindSwObject(SW *psw, int grffso, int oid, LO *ploContext, void *pcnodeContext);
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
LO *PloNew(int cid, LO *ploParent, int oid, int isplice);
int func_0013FAD0(int c, s16 *aid);
void func_001C9B08(SW *psw, LO *ploParent, int cid, int oid, int isplice, CBinaryInputStream *pbis, CPloSink *psink);
extern SW B_003DD490;

void LoadSwObjectsFromBrx(LO *ploParent, CBinaryInputStream *pbis, CPloSink *psinkParent)
{
    CCloneSink sinkClone;
    s16 aid[0x80];
    int c = pbis->S16Read();
    for (int i = 0; i < c; i++) {
        int kind = pbis->S8Read();
        switch (kind) {
        case -2:
        case -1:
        case 0:
            break;
        default:
            CBinaryInputStream_Read_thunk(pbis, kind * 2, aid);
            break;
        }
        CPloSink *psink = psinkParent;
        int cid = pbis->S16Read();
        int oid = pbis->S32Read();
        int isplice = pbis->S16Read();
        int cb = pbis->S32Read();
        switch (kind) {
        case -2:
        case -1: {
            int cloneid = MakeCloneId(B_003DD490.field_0x3F10, -1);
            void *pcnode = PcnodeFindOrAddClonePath(B_003DD490.pscopeDefault, 1, &cloneid);
            if (kind == -2) {
                if (PloFindSwObject_thunk(&B_003DD490, 0x405, oid, 0))
                    goto skip;
                sinkClone.grf = 1;
            } else {
                if (PloFindSwObject(&B_003DD490, 0x805, oid, 0, pcnode))
                    goto skip;
                sinkClone.grf = 0;
            }
            sinkClone.cloneid = cloneid;
            psink = &sinkClone;
        }
        case 0:
            break;
        default:
            if (func_0013FAD0(kind, aid))
                break;
            if (cid == 0x84 || cid == 0x85) {
                LO *plo = PloNew(cid, ploParent, oid, -1);
                ((LOFLAGGED *)plo)->field_0x50 = 1;
                plo->LoadFromBrx(pbis);
                if (psinkParent)
                    psinkParent->Append(1, &plo);
                continue;
            }
            goto skip;
        }
        if (FIsCidDerivedFrom(cid, 6)) {
            func_001C9B08(&B_003DD490, ploParent, cid, oid, isplice, pbis, psink);
        } else {
            LO *plo = PloNew(cid, ploParent, oid, isplice);
            plo->LoadFromBrx(pbis);
            if (psink)
                psink->Append(1, &plo);
        }
        continue;
    skip:
        CBinaryInputStream_Skip(pbis, cb);
    }
}
}

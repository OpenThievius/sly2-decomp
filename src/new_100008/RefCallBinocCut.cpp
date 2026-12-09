// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void *AddSeqRecordBinocCut(BASIC *);

extern "C" CRef RefCallBinocCut(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordBinocCut(object);
    return refResult;
}


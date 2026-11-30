// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BOMB;
extern "C" void DetonateBomb(BOMB *);

extern "C" CRef func_00104CF8(BOMB *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    DetonateBomb(object);
    return refResult;
}


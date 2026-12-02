// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
extern SW B_003DD490;
struct SAVEPATH { char b[0x10]; };
struct CFrame;
extern "C" void CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" void ConvertListToSavePath(int, SAVEPATH *);
extern "C" CRef RefSetSaveValue(void *, SAVEPATH *, CRef *, void *);
struct CStackFrame {
    char b[0x10];
    CStackFrame() asm("CStackFrame_Construct");
    ~CStackFrame() { CStackFrame_Destructor(this, 2); }
};

extern "C" CRef RefOpSetSaveValue(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    CStackFrame frame;
    SAVEPATH path;
    ConvertListToSavePath(aref[0].m_tag.m_n, &path);
    refResult = RefSetSaveValue(((char *)&B_003DD490.savevars), &path, &aref[1], &B_003D4A60);
    return refResult;
}

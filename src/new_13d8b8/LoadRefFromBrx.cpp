// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bis.h"
#include "cref.h"

extern "C" {
CRef *ConstructScriptValueQuadratic(CRef *self, struct CLQ *quadratic);
CRef *ConstructScriptValuePair(CRef *self, LM *range);
CRef *ConstructScriptValueVector(CRef *self, struct VECTOR *vector);
float ReadBufferedFloat(BufferedStream *);
int ReadBufferedS16(BufferedStream *);
int ReadBufferedS32(BufferedStream *);
unsigned int ReadBufferedU32(BufferedStream *);
int ReadBufferedU8(BufferedStream *);

/* reads a value of type otyp from the stream; a type it does not know gives Void */
#ifdef __mips__
CRef LoadRefFromBrx(unsigned int otyp, BufferedStream *pbis) return ref;
{
#else
CRef LoadRefFromBrx(unsigned int otyp, BufferedStream *pbis)
{
    CRef ref;
#endif
    CRef *pref = &ref;
    float ag[4];
    switch (otyp) {
    case 0: {
        int fValue = ReadBufferedU8(pbis) != 0;
        pref->m_tagk = TAGK_Bool;
        pref->m_tag.m_n = fValue;
        break;
    }
    case 5:
    case 6:
        pref->m_tag.m_n = ReadBufferedS32(pbis);
        pref->m_tagk = TAGK_S32;
        break;
    case 1:
        pref->m_tag.m_g = ReadBufferedFloat(pbis);
        pref->m_tagk = TAGK_F32;
        break;
    case 7: case 14: case 15: case 16: case 17: case 19: case 20: case 21: case 23:
        pref->m_tag.m_n = ReadBufferedS16(pbis);
        pref->m_tagk = TAGK_S32;
        break;
    case 9:
        for (int ig = 0; ig < 3; ig++)
            ag[ig] = ReadBufferedFloat(pbis);
        ConstructScriptValueQuadratic(pref, (CLQ *)ag);
        break;
    case 10:
        ag[0] = ReadBufferedFloat(pbis);
        ag[1] = ReadBufferedFloat(pbis);
        ConstructScriptValuePair(pref, (LM *)ag);
        break;
    case 2:
        for (int ig = 0; ig < 3; ig++)
            ag[ig] = ReadBufferedFloat(pbis);
        ConstructScriptValueVector(pref, (VECTOR *)ag);
        break;
    default:
        if (((int)(otyp & ~0x8000) >> 12) == 1) {
            pref->m_tag.m_n = ReadBufferedU32(pbis);
            pref->m_tagk = TAGK_S32;
            break;
        }
        pref->SetTag(TAGK_Void);
        break;
    }
#ifndef __mips__
    return ref;
#endif
}
}

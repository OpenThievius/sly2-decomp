#include "cref.h"
extern "C" {
CRef *ConstructScriptValueQuadratic(CRef *, float *);
CRef *ConstructScriptValuePair(CRef *, float *);
CRef *ConstructScriptValueVector(CRef *, float *);
float ReadBufferedFloat(int);
int ReadBufferedS16(int);
int ReadBufferedS32(int);
void SetTag__4CRef4TAGK(CRef *, int);
unsigned int ReadBufferedU32(int);
int ReadBufferedU8(int);
CRef *LoadRefFromBrx(CRef *ref, unsigned int kind, int stream) {
    float values[4];
    int index;
    int flag;
    float *cursor;
    switch (kind) {
    case 0:
        flag = ReadBufferedU8(stream) != 0;
        ref->m_tagk = TAGK_Bool;
        ref->m_tag.m_n = flag;
        break;
    case 5:
    case 6:
        ref->m_tag.m_n = ReadBufferedS32(stream);
        ref->m_tagk = TAGK_S32;
        break;
    case 1:
        ref->m_tag.m_g = ReadBufferedFloat(stream);
        ref->m_tagk = TAGK_F32;
        break;
    case 7: case 14: case 15: case 16: case 17: case 19: case 20: case 21: case 23:
        ref->m_tag.m_n = ReadBufferedS16(stream);
        ref->m_tagk = TAGK_S32;
        break;
    case 9:
        cursor = values;
        index = 2;
        do {
            index -= 1;
            *cursor = ReadBufferedFloat(stream);
            cursor += 1;
        } while (index >= 0);
        ConstructScriptValueQuadratic(ref, values);
        break;
    case 10:
        values[0] = ReadBufferedFloat(stream);
        values[1] = ReadBufferedFloat(stream);
        ConstructScriptValuePair(ref, values);
        break;
    case 2:
        cursor = values;
        index = 2;
        do {
            index -= 1;
            *cursor = ReadBufferedFloat(stream);
            cursor += 1;
        } while (index >= 0);
        ConstructScriptValueVector(ref, values);
        break;
    default:
        if (((int)(kind & 0xFFFF7FFF) >> 0xC) == 1) {
            ref->m_tag.m_n = ReadBufferedU32(stream);
            ref->m_tagk = TAGK_S32;
            break;
        }
        SetTag__4CRef4TAGK(ref, 0x24);
        break;
    }
    return ref;
}
}

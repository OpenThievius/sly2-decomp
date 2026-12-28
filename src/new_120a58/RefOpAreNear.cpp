#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" int FFloatsNear(float a, float b, float tolerance);

// Whether the first two numbers are within the third of each other.
extern "C" CRef *RefOpAreNear(CRef *result, int count, CRef *args, CFrame *frame)
{
    float values[3];
    for (int index = 0; index < 3; index++) {
        if (args[index].m_tagk == TAGK_S32) {
            values[index] = (float)args[index].m_tag.m_n;
        } else {
            values[index] = args[index].m_tag.m_g;
        }
    }
    int near = FFloatsNear(values[0], values[1], values[2]);
    result->m_tagk = TAGK_Bool;
    result->m_tag.m_n = near != 0;
    return result;
}

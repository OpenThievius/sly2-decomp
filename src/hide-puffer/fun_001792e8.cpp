#include "goals.h"
extern "C" int func_001792E8(GOALFOLLOWCRVANIM *arg0)
{
    int state = arg0->state;
    int result = 0;
    if (state < 2) {
        if (state >= 0) {
            result = 1;
            if (arg0->tStuck < 0.0f)
                ; else
                result = 0;
        }
    }
    return result;
}

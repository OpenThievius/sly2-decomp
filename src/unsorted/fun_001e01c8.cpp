#include "types.h"
#include "jsg.h"
extern "C" void func_001E01C8(JSG *jsg, int value)
{
    if (value > 0) {
        if (value < 0x200) {
            if (jsg->phase < 2) {
                jsg->cjsgeMax = value;
                jsg->fOwnsAjsge = 1;
            }
        }
    }
}

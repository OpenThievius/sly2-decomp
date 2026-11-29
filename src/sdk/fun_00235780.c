#include "ee.h"
int func_00235780(int ch)
{
    while (EE_REGISTER(volatile unsigned int, 0x1000F130) & 0x8000) {
    }
    EE_REGISTER(volatile unsigned char, 0x1000F180) = ch;
    return ch;
}

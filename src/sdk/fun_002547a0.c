#include "types.h"
#include "mpeg.h"
extern int func_00252148(MPEGDEC *decoder, int bitCount);
void func_002547A0(MPEGDEC *decoder) {
    int count;
    int index;
    if (decoder->field_0x14C != 0) {
        if (decoder->repeatFirstField == 0) {
            count = 1;
        } else {
            count = decoder->topFieldFirst != 0 ? 3 : 2;
        }
    } else if (decoder->pictureStructure != 3) {
        count = 1;
    } else {
        count = decoder->repeatFirstField != 0 ? decoder->pictureStructure : 2;
    }
    for (index = 0; index < count; index++) {
        decoder->frameCenterHorizontal[index] = func_00252148(decoder, 16);
        func_00252148(decoder, 1);
        decoder->frameCenterVertical[index] = func_00252148(decoder, 16);
        func_00252148(decoder, 1);
    }
}

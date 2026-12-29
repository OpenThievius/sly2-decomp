#include "types.h"
#include "mpeg.h"
extern int GetIpuBits(MPEGDEC *decoder, int bitCount);
void _pictureDisplayExtension(MPEGDEC *decoder) {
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
        decoder->frameCenterHorizontal[index] = GetIpuBits(decoder, 16);
        GetIpuBits(decoder, 1);
        decoder->frameCenterVertical[index] = GetIpuBits(decoder, 16);
        GetIpuBits(decoder, 1);
    }
}

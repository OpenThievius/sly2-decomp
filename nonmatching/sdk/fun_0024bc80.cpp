/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"

extern "C" {
struct MPEGSTREAM;
void func_0024B9F0(MPEGDEC *, MPEGSTREAM *);
void func_0024C670(MPEGDEC *, MPEGPICTURE *);
int func_00236918(char *, int, const char *, ...);
void func_0024FA38(MPEGDEC *, const char *);
extern const char D_002AC438[];
extern const u32 D_002C8398[];

void func_0024BC80(MPEGDEC *decoder, MPEGPICTURE *picture) {
    MPEGTIMING *timing = decoder->timing;
    if (decoder->timingEnabled && picture->timestamp < 0 && decoder->field_0x98 >= 0) {
        s32 scale = (s32)decoder->timingRate;
        s64 value = decoder->timingScale;
        int carry = (scale & 1) & (decoder->timingCount & 1) & (value & 1);
        s64 product = value * scale;
        int half = (s32)((s64)((u64)product << 31) >> 32);
        timing->current = (s32)(decoder->field_0x98 + half + carry);
        if ((scale & value & 1) != 0)
            decoder->timingCount++;
    } else {
        timing->current = picture->timestamp;
    }
    if (decoder->timestampState == 2) {
        if (decoder->pendingTimestamp >= 0) {
            timing->current = decoder->pendingTimestamp;
            decoder->timestampState = 0;
            decoder->pendingTimestamp = -1;
        }
    }
    timing->input = picture->input;
    timing->flags = ((u64)picture->field_2C[2] << 8) | picture->field_2C[0]
        | ((u64)picture->field_2C[5] << 5) | ((u64)picture->field_2C[4] << 6)
        | ((u64)picture->field_2C[3] << 7) | ((u64)picture->field_2C[1] << 3);
    int selector = decoder->strideSelect;
    decoder->field_0x98 = (s32)timing->current;
    decoder->pictureField5C = picture->field_5C;
    decoder->timingRate = ((const u32 *)D_002C8398)[(timing->flags >> 5) & 15];
    decoder->pictureField60 = picture->field_60;
    decoder->pictureFields[0] = picture->field_44[0];
    decoder->pictureFields[1] = picture->field_44[1];
    decoder->pictureFields[2] = picture->field_44[2];
    decoder->pictureFields[3] = picture->field_44[3];
    decoder->pictureFields[4] = picture->field_44[4];
    decoder->pictureFields[5] = picture->field_44[5];
    int valid;
    if (selector != 0) {
        valid = decoder->field_0xF0 >= picture->macroblockWidth && selector >= picture->macroblockHeight;
    } else {
        valid = decoder->strideStep >= picture->macroblockWidth * picture->macroblockHeight;
    }
    if (!valid) {
        char message[0x100];
        func_00236918(message, sizeof(message), D_002AC438, picture->macroblockWidth, picture->macroblockHeight);
        func_0024FA38(decoder, message);
    } else if (picture->flags == 1) {
        if (decoder->usePictureDecode)
            func_0024C670(decoder, picture);
        else
            func_0024B9F0(decoder, (MPEGSTREAM *)picture);
        if (decoder->field_0x8 != 2) {
            decoder->field_0x8 = 2;
            decoder->field_0xC0 = decoder->field_0x128;
        }
        decoder->stop = 1;
    }
}
}

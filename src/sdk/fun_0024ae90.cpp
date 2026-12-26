// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
extern "C" {

int func_0024AE90(MPEGDEC *decoder, int arg1) {
    int state = decoder->pictureStructure;
    int mode = decoder->pictureCodingType;
    MPEGPICTURE *picture = 0;
    int result = 0;
    int limit = (state == 3) ? 2 : 4;
    if (mode == 3) {
        decoder->framePictures[2] = decoder->framePictures[3];
        decoder->topPictures[2] = decoder->topPictures[3];
        decoder->bottomPictures[2] = decoder->bottomPictures[3];
        if (decoder->indexB4 + decoder->indexB8 >= limit) {
            decoder->field_0xFC = 0;
            decoder->field_0x1B8 = 0;
            decoder->field_0x1B4 = 0;
        }
        if ((decoder->field_0xFC != 0 || decoder->field_0x1B8 != 0) && decoder->field_0x1B4 == 0) {
            decoder->framePictures[0]->flags = 0;
            decoder->topPictures[0]->flags = 0;
            decoder->bottomPictures[0]->flags = 0;
            state = decoder->pictureStructure;
        }
        decoder->field_0xFC = 0;
        decoder->field_0x1B8 = 0;
        if (state == 3) {
            if (decoder->framePictures[0]->flags == 1 || decoder->field_0x1B4 != 0) {
                if (decoder->framePictures[1]->flags == 1) {
                    result = 1;
                } else {
                    result = 0;
                }
            }
        } else if ((decoder->topPictures[0]->flags == 1 && decoder->bottomPictures[0]->flags == 1) || decoder->field_0x1B4 != 0) {
            if (decoder->topPictures[1]->flags == 1) {
                if (decoder->bottomPictures[1]->flags == 1) {
                    result = 1;
                } else {
                    result = 0;
                }
            }
        }
    } else {
        if (arg1 == 0) {
            MPEGPICTURE *first = decoder->framePictures[0];
            MPEGPICTURE *second = decoder->framePictures[1];
            decoder->framePictures[1] = first;
            first = decoder->topPictures[0];
            MPEGPICTURE *third = decoder->topPictures[1];
            decoder->topPictures[1] = first;
            first = decoder->bottomPictures[0];
            MPEGPICTURE *fourth = decoder->bottomPictures[1];
            decoder->framePictures[0] = second;
            decoder->topPictures[0] = third;
            decoder->bottomPictures[0] = fourth;
            decoder->bottomPictures[1] = first;
        }
        decoder->framePictures[2] = decoder->framePictures[1];
        decoder->topPictures[2] = decoder->topPictures[1];
        decoder->bottomPictures[2] = decoder->bottomPictures[1];
        if (state == 3) {
            if (mode != 2 || decoder->framePictures[0]->flags == 1) {
                result = 1;
            }
        } else {
            MPEGPICTURE *chosen = (state == 1) ? decoder->bottomPictures[1] : decoder->topPictures[1];
            if (mode != 2) {
                result = 1;
            } else if ((arg1 != 0 && chosen->flags == 1) || (decoder->topPictures[0]->flags == 1 && decoder->bottomPictures[0]->flags == 1)) {
                result = 1;
            }
        }
    }
    switch (state) {
    case 1:
        picture = decoder->topPictures[2];
        break;
    case 3:
        picture = decoder->framePictures[2];
        break;
    case 2:
        picture = decoder->bottomPictures[2];
        break;
    }
    picture->flags = 0;
    picture->timestamp = decoder->timestampLow;
    picture->field_2C[0] = decoder->pictureCodingType;
    picture->input = decoder->timestampHigh;
    picture->field_2C[1] = decoder->pictureStructure;
    picture->field_2C[2] = decoder->field_0x14C;
    picture->field_2C[3] = decoder->field_0x198;
    picture->field_2C[4] = decoder->topFieldFirst;
    picture->field_2C[5] = decoder->repeatFirstField;
    picture->field_44[0] = decoder->frameCenterHorizontal[0];
    picture->field_44[1] = decoder->frameCenterHorizontal[1];
    picture->field_44[2] = decoder->frameCenterHorizontal[2];
    picture->field_44[3] = decoder->frameCenterVertical[0];
    picture->field_44[4] = decoder->frameCenterVertical[1];
    picture->field_44[5] = decoder->frameCenterVertical[2];
    picture->field_5C = decoder->field_0x158;
    picture->field_60 = decoder->field_0x15C;
    return result;
}
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
int GetIpuBits(MPEGDEC *, int);
void _extensionAndUserData(MPEGDEC *);
void func_002544C0(MPEGDEC *, int);
void _pictureHeader(MPEGDEC *decoder) {
    int temporalReference;
    int firstAfterGroup;
    int previous;
    int pictureIndex;
    temporalReference = GetIpuBits(decoder, 10);
    decoder->pictureCodingType = GetIpuBits(decoder, 3);
    GetIpuBits(decoder, 0x10);
    if ((u32) (decoder->pictureCodingType - 2) < 2U) {
        decoder->fullPelForward = GetIpuBits(decoder, 1);
        decoder->forwardCode = GetIpuBits(decoder, 3);
    }
    if (decoder->pictureCodingType == 3) {
        decoder->fullPelBackward = GetIpuBits(decoder, 1);
        decoder->backwardCode = GetIpuBits(decoder, 3);
    }
    while (GetIpuBits(decoder, 1) != 0) {
        func_002544C0(decoder, 8);
    }
    _extensionAndUserData(decoder);
    firstAfterGroup = 0;
    previous = 0;
    if (decoder->pictureCodingType != 3 && temporalReference != 0) {
        if (temporalReference < 0) {
            firstAfterGroup = decoder->newGop == 0;
        }
        decoder->newGop = 0;
        previous = temporalReference;
    }
    pictureIndex = decoder->gopBase + temporalReference;
    decoder->pictureIndex = pictureIndex;
    if (firstAfterGroup != 0 && previous >= temporalReference) {
        decoder->pictureIndex = pictureIndex + 0x400;
    }
    {
        int current = decoder->maxPictureIndex;
        int limit = decoder->pictureIndex;
        if (current < limit) current = limit;
        decoder->maxPictureIndex = current;
    }
}

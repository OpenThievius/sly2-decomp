// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
#include "mpeg.h"

void ResetMpegWorkArea(MPEGWORKAREA *);
int _alalcAlloc(MPEGDEC *, MPEGWORKAREA *, int, int);

void InitMpegFrameBuffers(MPEGHANDLE *mpeg)
{
    MPEGDEC *context = mpeg->state;
    int mode = context->field_0x858;
    int width;
    int height;
    int mbHeight;
    MPEGPICTURE *frame0, *frame1, *frame2, *frame3, *frame4, *frame5, *frame6, *frame7, *frame8;
    unsigned size;

    if (mode == 0) {
        context->pictureStructure = 3;
        context->framePredFrameDct = context->field_0x198 = context->field_0x150 = context->field_0x14C = 1;
        context->field_0x154 = 5;
    }
    context->width = (context->field_0x134 + 15) >> 4;
    if (mode != 0 && context->field_0x14C == 0) {
        mbHeight = ((context->field_0x138 + 31) >> 5) * 2;
    } else {
        mbHeight = (context->field_0x138 + 15) >> 4;
    }
    context->height = mbHeight;
    height = mbHeight * 16;
    width = context->width * 16;
    if (width != mpeg->field_0x0 || height != mpeg->field_0x4) {
        mpeg->field_0x0 = width;
        mpeg->field_0x4 = height;
        size = (unsigned)(width * 384 * height) >> 8;
        ResetMpegWorkArea(&context->workArea);
        context->pictureMemory[0] = _alalcAlloc(context, &context->workArea, size, 64);
        context->pictureMemory[1] = _alalcAlloc(context, &context->workArea, size, 64);
        context->pictureMemory[2] = _alalcAlloc(context, &context->workArea, size, 64);
        if (context->sameFrame == 0) {
            int offset = mpeg->field_0x0 * mpeg->field_0x4 / 512 * 384;
            int buffer0 = EE_PHYSICAL(context->pictureMemory[0]) | 0x20000000;
            int buffer1 = EE_PHYSICAL(context->pictureMemory[1]) | 0x20000000;
            int buffer2 = EE_PHYSICAL(context->pictureMemory[2]) | 0x20000000;
            context->pictures[0].address = buffer0;
            context->pictures[1].address = buffer1;
            context->pictures[3].address = buffer0;
            context->pictures[4].address = buffer1;
            context->pictures[2].address = buffer2;
            context->pictures[5].address = buffer2;
            context->pictures[6].address = buffer0 + offset;
            context->pictures[7].address = buffer1 + offset;
            context->pictures[8].address = buffer2 + offset;
        } else if (context->sameFrame == 1) {
            int offset = mpeg->field_0x0 * mpeg->field_0x4 / 512 * 384;
            int buffer0 = context->pictureMemory[0];
            int buffer1 = context->pictureMemory[1];
            int buffer2 = context->pictureMemory[2];
            context->pictures[0].address = buffer0;
            context->pictures[1].address = buffer1;
            context->pictures[3].address = buffer0;
            context->pictures[4].address = buffer1;
            context->pictures[2].address = buffer2;
            context->pictures[5].address = buffer2;
            context->pictures[6].address = buffer0 + offset;
            context->pictures[7].address = buffer1 + offset;
            context->pictures[8].address = buffer2 + offset;
        }
        frame0 = &context->pictures[0];
        frame1 = &context->pictures[1];
        frame2 = &context->pictures[2];
        frame3 = &context->pictures[3];
        frame4 = &context->pictures[4];
        frame5 = &context->pictures[5];
        frame6 = &context->pictures[6];
        frame7 = &context->pictures[7];
        frame8 = &context->pictures[8];
        frame0->width = width;
        frame0->height = height;
        frame0->macroblockWidth = width >> 4;
        frame0->macroblockHeight = height >> 4;
        frame1->width = width;
        frame1->height = height;
        frame1->macroblockWidth = width >> 4;
        frame1->macroblockHeight = height >> 4;
        frame2->width = width;
        frame2->height = height;
        frame2->macroblockWidth = width >> 4;
        frame2->macroblockHeight = height >> 4;
        frame3->width = width;
        frame3->height = height / 2;
        frame3->macroblockWidth = width >> 4;
        frame3->macroblockHeight = height / 2 >> 4;
        frame4->width = width;
        frame4->height = height / 2;
        frame4->macroblockWidth = width >> 4;
        frame4->macroblockHeight = height / 2 >> 4;
        frame5->width = width;
        frame5->height = height / 2;
        frame5->macroblockWidth = width >> 4;
        frame5->macroblockHeight = height / 2 >> 4;
        frame6->width = width;
        frame6->height = height / 2;
        frame6->macroblockWidth = width >> 4;
        frame6->macroblockHeight = height / 2 >> 4;
        frame7->width = width;
        frame7->height = height / 2;
        frame7->macroblockWidth = width >> 4;
        frame7->macroblockHeight = height / 2 >> 4;
        frame8->width = width;
        frame8->height = height / 2;
        frame8->macroblockWidth = width >> 4;
        frame8->macroblockHeight = height / 2 >> 4;
    }
}

// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "mpeg.h"
extern "C" {
void PredictMpegBlock(MPEGDEC *mpeg, int source, int sourceField, int destinationField, int offset, int height, int x, int y,
                   int dx, int dy, int fieldBased, int average);
void _DualPrimeVectors(MPEGDEC *mpeg, int dualPrime[2][2], int *dmvector, int mvx, int mvy);
void func_0024FA90(MPEGDEC *mpeg, const char *format, ...);

void CompensateMacroblockMotion(MPEGDEC *mpeg, int x, int y, int macroblockType, int motionType, int vectors[2][2][2], int fieldSelect[2][2],
                   int *dmvector) {
    int average = 0;
    int select = 1;
    int dualPrime[2][2];
    mpeg->buffers[mpeg->bufferIndex].blockCount = 0;
    if ((macroblockType & 8) || mpeg->pictureCodingType == 2) {
        if (mpeg->pictureStructure == 3) {
            if (motionType == 2 || !(macroblockType & 8)) {
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
            } else if (motionType == 1) {
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], fieldSelect[0][0], 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, 1, 0);
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], fieldSelect[1][0], 1, 0, 8, x, y, vectors[1][0][0], vectors[1][0][1] >> 1, 1, 0);
            } else if (motionType == 3) {
                _DualPrimeVectors(mpeg, dualPrime, dmvector, vectors[0][0][0], vectors[0][0][1] >> 1);
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], 0, 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, 1, 0);
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], 1, 0, 0, 8, x, y, dualPrime[0][0], dualPrime[0][1], 1, 1);
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], 1, 1, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, 1, 0);
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[0], 0, 1, 0, 8, x, y, dualPrime[1][0], dualPrime[1][1], 1, 1);
            } else {
                func_0024FA90(mpeg, "(a) invalid motion_type(%d)-0", motionType);
            }
        } else {
            int currentField = mpeg->pictureStructure == 2;
            int frames[2][2];
            frames[0][0] = (int)(sptr)mpeg->topPictures[0];
            frames[0][1] = (int)(sptr)mpeg->bottomPictures[0];
            frames[1][0] = (int)(sptr)mpeg->topPictures[1];
            frames[1][1] = (int)(sptr)mpeg->bottomPictures[1];
            if (mpeg->pictureCodingType == 2 && mpeg->field_0x130 && currentField != fieldSelect[0][0]) {
                select = 1;
            } else {
                select = 0;
            }
            if (motionType == 1 || !(macroblockType & 8)) {
                PredictMpegBlock(mpeg, frames[select][fieldSelect[0][0]], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
            } else if (motionType == 2) {
                PredictMpegBlock(mpeg, frames[select][fieldSelect[0][0]], 0, 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
                select = mpeg->pictureCodingType == 2 && mpeg->field_0x130 && currentField != fieldSelect[1][0];
                PredictMpegBlock(mpeg, frames[select][fieldSelect[1][0]], 0, 0, 8, 8, x, y, vectors[1][0][0], vectors[1][0][1], 0, 0);
            } else if (motionType == 3) {
                if (mpeg->field_0x130) {
                    select = 1;
                } else {
                    select = 0;
                }
                _DualPrimeVectors(mpeg, dualPrime, dmvector, vectors[0][0][0], vectors[0][0][1]);
                PredictMpegBlock(mpeg, frames[0][currentField], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
                PredictMpegBlock(mpeg, frames[select][!currentField], 0, 0, 0, 16, x, y, dualPrime[0][0], dualPrime[0][1], 0, 1);
            } else {
                func_0024FA90(mpeg, "(b) invalid motion_type(%d)-1", motionType);
            }
        }
        average = 1;
    }
    if (macroblockType & 4) {
        if (mpeg->pictureStructure == 3) {
            select = 1;
            if (motionType == 2) {
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[1], 0, 0, 0, 16, x, y, vectors[0][1][0], vectors[0][1][1], 0, average);
            } else {
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[1], fieldSelect[0][1], 0, 0, 8, x, y, vectors[0][1][0], vectors[0][1][1] >> 1, select, average);
                PredictMpegBlock(mpeg, (int)(sptr)mpeg->framePictures[1], fieldSelect[1][1], 1, 0, 8, x, y, vectors[1][1][0], vectors[1][1][1] >> 1, select, average);
            }
        } else {
            if (motionType == 1) {
                PredictMpegBlock(mpeg, (fieldSelect[0][1] ? (int)(sptr)mpeg->bottomPictures[1] : (int)(sptr)mpeg->topPictures[1]), 0, 0, 0, 16, x, y, vectors[0][1][0], vectors[0][1][1], 0, average);
            } else if (motionType == 2) {
                PredictMpegBlock(mpeg, (fieldSelect[0][1] ? (int)(sptr)mpeg->bottomPictures[1] : (int)(sptr)mpeg->topPictures[1]), 0, 0, 0, 8, x, y, vectors[0][1][0], vectors[0][1][1], 0, average);
                PredictMpegBlock(mpeg, (fieldSelect[1][1] ? (int)(sptr)mpeg->bottomPictures[1] : (int)(sptr)mpeg->topPictures[1]), 0, 0, 8, 8, x, y, vectors[1][1][0], vectors[1][1][1], 0, average);
            } else {
                func_0024FA90(mpeg, "(c) invalid motion_type(%d)-2", motionType);
            }
        }
    }
}
}

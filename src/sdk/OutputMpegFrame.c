/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "mpeg.h"
extern char RO_002AC438[];
extern u32 g_atimingRateMpeg[];
int func_00236918(char *, int, const char *, ...);
void _Error(MPEGDEC *, const char *);
void func_0024C670(MPEGDEC *, MPEGPICTURE *);
void CopyViaScratchpadDma(MPEGDEC *, MPEGPICTURE *);

static inline void SetCircuit(MPEGDEC *decoder, s64 *pdispfb, s64 *pdisplay, s64 *ppmode, MPEGPICTURE *picture)
{
    if (decoder->timingEnabled != 0 && picture->timestamp < 0 && decoder->field_0x98 >= 0) {
        int field = (int)decoder->timingRate;
        s64 odd = field & 1;
        s64 f90odd = decoder->timingScale & 1;
        int bit = odd & (decoder->timingCount & 1) & f90odd;
        int half = (int)((decoder->timingScale * field) >> 1);
        *pdispfb = decoder->field_0x98 + (half + bit);
        if (odd & decoder->timingScale)
            decoder->timingCount++;
    } else {
        *pdispfb = picture->timestamp;
    }
    if (decoder->timestampState == 2 && decoder->pendingTimestamp >= 0) {
        *pdispfb = decoder->pendingTimestamp;
        decoder->timestampState = 0;
        decoder->pendingTimestamp = -1;
    }
    *pdisplay = picture->input;
    *ppmode = (s64)picture->field_2C[2] << 8 | (s64)picture->field_2C[3] << 7 | (s64)picture->field_2C[4] << 6 | (s64)picture->field_2C[5] << 5 | (s64)picture->field_2C[1] << 3 | (s64)picture->field_2C[0];
}

/* whether the frame buffer holds the picture; reports it when it does not */
static inline int FCheckFrameSize(MPEGDEC *decoder, MPEGPICTURE *picture)
{
    char buf[0x100];
    int fOk;
    if (decoder->strideSelect != 0)
        fOk = decoder->field_0xF0 >= picture->width && decoder->strideSelect >= picture->height;
    else
        fOk = decoder->strideStep >= picture->macroblockWidth * picture->macroblockHeight;
    if (!fOk) {
        func_00236918(buf, 0x100, RO_002AC438, picture->width, picture->height);
        _Error(decoder, buf);
    }
    return fOk;
}

void OutputMpegFrame(MPEGDEC *decoder, MPEGPICTURE *picture, int unused)
{
    int fOk;

    SetCircuit(decoder, &decoder->handle->field_0x10, &decoder->handle->field_0x18, &decoder->handle->field_0x20, picture);
    decoder->field_0x98 = (int)decoder->handle->field_0x10;
    decoder->timingRate = g_atimingRateMpeg[(int)(decoder->handle->field_0x20 >> 5) & 0xF];
    decoder->pictureField5C = picture->field_5C;
    decoder->pictureField60 = picture->field_60;
    decoder->pictureFields[0] = picture->field_44[0];
    decoder->pictureFields[1] = picture->field_44[1];
    decoder->pictureFields[2] = picture->field_44[2];
    decoder->pictureFields[3] = picture->field_44[3];
    decoder->pictureFields[4] = picture->field_44[4];
    decoder->pictureFields[5] = picture->field_44[5];

    fOk = FCheckFrameSize(decoder, picture);
    if (fOk && picture->flags == 1) {
        if (decoder->usePictureDecode != 0)
            func_0024C670(decoder, picture);
        else
            CopyViaScratchpadDma(decoder, picture);
        if (decoder->field_0x8 != 2) {
            decoder->field_0x8 = 2;
            decoder->field_0xC0 = decoder->field_0x128;
        }
        decoder->stop = 1;
    }
}

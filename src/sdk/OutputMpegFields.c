#include "types.h"
#include "mpeg.h"
extern char RO_002AC438[];
int func_00236918(char *, int, const char *, ...);
void _Error(MPEGDEC *, char *);
void func_0024C670(MPEGDEC *, MPEGPICTURE *);
void CopyViaScratchpadDma(MPEGDEC *, MPEGPICTURE *);

static inline void SetCircuit(MPEGDEC *p, s64 *pdispfb, s64 *pdisplay, s64 *ppmode, MPEGPICTURE *pic)
{
    if (p->timingEnabled != 0 && pic->timestamp < 0 && p->field_0x98 >= 0) {
        int field = (int)p->timingRate;
        s64 odd = field & 1;
        s64 f90odd = p->timingScale & 1;
        int bit = odd & (p->timingCount & 1) & f90odd;
        int half = (int)((p->timingScale * field) >> 1);
        *pdispfb = p->field_0x98 + (half + bit);
        if (odd & p->timingScale)
            p->timingCount++;
    } else {
        *pdispfb = pic->timestamp;
    }
    if (p->timestampState == 2 && p->pendingTimestamp >= 0) {
        *pdispfb = p->pendingTimestamp;
        p->timestampState = 0;
        p->pendingTimestamp = -1;
    }
    *pdisplay = pic->input;
    *ppmode = (s64)pic->field_2C[2] << 8 | (s64)pic->field_2C[3] << 7 | (s64)pic->field_2C[4] << 6 | (s64)pic->field_2C[5] << 5 | (s64)pic->field_2C[1] << 3 | (s64)pic->field_2C[0];
}

/* whether the frame buffer holds the picture; reports it when it does not */
static inline int FCheckFrameSize(MPEGDEC *p, MPEGPICTURE *pic)
{
    char buf[0x100];
    int fOk;
    if (p->strideSelect != 0)
        fOk = p->field_0xF0 >= pic->width && p->strideSelect >= pic->height;
    else
        fOk = p->strideStep >= pic->macroblockWidth * pic->macroblockHeight;
    if (!fOk) {
        func_00236918(buf, 0x100, RO_002AC438, pic->width, pic->height);
        _Error(p, buf);
    }
    return fOk;
}

void OutputMpegFields(MPEGDEC *p, MPEGPICTURE *pic1, MPEGPICTURE *pic2)
{
    int mask = 0;
    MPEGPICTURE *picA;
    MPEGPICTURE *picB;
    int fOk;

    if (p->pictureStructure == 2) {
        picA = pic1;
        picB = pic2;
        mask = 0x40;
    } else {
        picA = pic2;
        picB = pic1;
    }
    SetCircuit(p, &p->handle->field_0x10, &p->handle->field_0x18, &p->handle->field_0x20, picA);
    p->field_0x98 = (int)p->handle->field_0x10;
    p->timingRate = 1;
    SetCircuit(p, &p->handle->field_0x28, &p->handle->field_0x30, &p->handle->field_0x38, picB);
    p->field_0x98 = (int)p->handle->field_0x28;
    p->timingRate = 1;

    p->handle->field_0x20 |= mask;
    p->handle->field_0x38 |= mask;
    p->pictureField5C = picA->field_5C;
    p->pictureField60 = picA->field_60;
    p->pictureFields[0] = picA->field_44[0];
    p->pictureFields[1] = picB->field_44[1];
    p->pictureFields[3] = picA->field_44[3];
    p->pictureFields[4] = picB->field_44[4];

    fOk = FCheckFrameSize(p, pic1);
    if (fOk && pic1->flags == 1 && pic2->flags == 1) {
        pic1->macroblockHeight *= 2;
        if (p->usePictureDecode != 0)
            func_0024C670(p, pic1);
        else
            CopyViaScratchpadDma(p, pic1);
        pic1->macroblockHeight >>= 1;
        if (p->field_0x8 != 2) {
            p->field_0x8 = 2;
            p->field_0xC0 = p->field_0x128;
        }
        p->stop = 1;
    }
}

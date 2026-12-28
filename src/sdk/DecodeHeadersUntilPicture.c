/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mpeg.h"
typedef struct Request_2544C8 {
    s32 kind;
    s64 low;
    s64 high;
} Request_2544C8;
int DispatchMpegCallback(MPEGHANDLE *, Request_2544C8 *);
u32 GetIpuBits(MPEGDEC *, int);
s32 PeekIpuBits(MPEGDEC *, int);
void _sequenceHeader(MPEGDEC *);
void _groupOfPicturesHeader(MPEGDEC *);
void _pictureHeader(MPEGDEC *);
void func_002544C0(MPEGDEC *, int);
void AlignIpuByte(MPEGDEC *);
s32 DecodeHeadersUntilPicture(MPEGDEC *decoder) {
    Request_2544C8 request;
    u32 startCode;
    for (;;) {
        if (decoder->field_0x878 != 0) {
            return -1;
        }
        AlignIpuByte(decoder);
        while (PeekIpuBits(decoder, 0x18) != 1 && decoder->field_0x878 == 0) {
            func_002544C0(decoder, 8);
        }
        startCode = GetIpuBits(decoder, 0x20);
        switch (startCode) {
        case 0x1B3: /* sequence header */
            _sequenceHeader(decoder);
            break;
        case 0x1B8: /* group of pictures header */
            _groupOfPicturesHeader(decoder);
            break;
        case 0x100: /* picture header */
            _pictureHeader(decoder);
            request.kind = 5;
            request.low = -1;
            request.high = -1;
            DispatchMpegCallback(decoder->handle, &request);
            decoder->timestampLow = request.low;
            decoder->timestampHigh = request.high;
            return decoder->pictureCodingType;
        case 0x1B7: /* sequence end */
            return 0;
        }
    }
}

#include "bmp.h"

/* the first 0x18 bytes of a BMP, up to cqw */
struct Bytes24 { char bytes[24]; };
extern "C" {
/* copies a bitmap's header and counts the quadwords of its pixels */
BMP *CopyBmpHeader(BMP *destination, BMP *source) {
    *(Bytes24 *)destination = *(Bytes24 *)source;
    destination->cqw = ((u32)destination->cbPixels + 0xF) >> 4;
    return destination;
}
}

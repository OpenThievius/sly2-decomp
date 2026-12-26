#include "bmp.h"

/* the part of a BMP read from the stream */
struct Bytes24 { char bytes[24]; };
extern "C" {
BMP *CopyBmpHeader(BMP *destination, BMP *source) {
    *(Bytes24 *)destination = *(Bytes24 *)source;
    destination->cqw = ((u32)destination->cbPixels + 0xF) >> 4;
    return destination;
}
}

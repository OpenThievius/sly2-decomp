#include "types.h"
#include "mpeg.h"
extern "C" {
void func_0024BC80(MPEGDEC *, MPEGPICTURE *, int);
void func_0024BF40(MPEGDEC *, MPEGPICTURE *, MPEGPICTURE *, int);
void func_0024C420(MPEGDEC *mpeg, int count, int decode) {
    if (decode != 0) {
        MPEGPICTURE *source;
        MPEGPICTURE *other;
        if (mpeg->pictureStructure == 3) {
            if (mpeg->pictureCodingType == 3) {
                source = mpeg->framePictures[3];
            } else {
                source = mpeg->framePictures[0];
            }
            func_0024BC80(mpeg, source, count - 1);
        } else {
            if (mpeg->pictureCodingType == 3) {
                source = mpeg->topPictures[3];
                other = mpeg->bottomPictures[3];
            } else {
                source = mpeg->topPictures[0];
                other = mpeg->bottomPictures[0];
            }
            func_0024BF40(mpeg, source, other, count - 1);
        }
    }
    if (mpeg->timestampState == 1) {
        mpeg->timestampState = 2;
    }
}
}

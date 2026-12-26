#include "types.h"
#include "mpeg.h"
extern "C" {
void func_0024BC80(MPEGDEC *, MPEGPICTURE *, int);
void func_0024BF40(MPEGDEC *, MPEGPICTURE *, MPEGPICTURE *, int);
void func_0024FA38(MPEGDEC *, const char *, int);
int func_0024C360(MPEGHANDLE *owner) {
    MPEGDEC *mpeg = owner->state;
    int result = 0;
    if (mpeg->field_0x4 != 0) {
        if (mpeg->field_0x8 != 0) {
            int count = mpeg->field_0x128;
            if (mpeg->field_0x130 != 0) {
                func_0024FA38(mpeg, "the second field is missing", count);
            } else {
                if (mpeg->pictureStructure == 3) {
                    func_0024BC80(mpeg, mpeg->framePictures[1], count - 1);
                } else {
                    func_0024BF40(mpeg, mpeg->topPictures[1], mpeg->bottomPictures[1], count - 1);
                }
            }
            result = 1;
            mpeg->field_0x130 = 0;
            owner->field_0x8 = mpeg->field_0x128 - mpeg->field_0xC0;
            mpeg->field_0x4 = 0;
        }
    }
    return result;
}
}

#include "types.h"
#include "mpeg.h"
extern "C" {
void OutputMpegFrame(MPEGDEC *, MPEGPICTURE *, int);
void OutputMpegFields(MPEGDEC *, MPEGPICTURE *, MPEGPICTURE *, int);
void _Error(MPEGDEC *, const char *);
int FlushMpegLastPicture(MPEGHANDLE *owner) {
    MPEGDEC *mpeg = owner->state;
    int result = 0;
    if (mpeg->field_0x4 != 0) {
        if (mpeg->field_0x8 != 0) {
            int count = mpeg->field_0x128;
            if (mpeg->field_0x130 != 0) {
                _Error(mpeg, "the second field is missing");
            } else {
                if (mpeg->pictureStructure == 3) {
                    OutputMpegFrame(mpeg, mpeg->framePictures[1], count - 1);
                } else {
                    OutputMpegFields(mpeg, mpeg->topPictures[1], mpeg->bottomPictures[1], count - 1);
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

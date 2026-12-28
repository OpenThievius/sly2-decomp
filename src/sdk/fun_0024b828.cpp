#include "types.h"
#include "mpeg.h"
extern "C" {
extern char RO_002AC3D8[];
extern char RO_002AC3F8[];
void _Error(MPEGDEC *, const char *);
int DecodeMpegPictureSlices(MPEGDEC *);
}

extern "C" int func_0024B828(MPEGDEC *pmpeg)
{
    MPEGPICTURE *ppic;
    if (pmpeg->pictureStructure == 3) {
        if (pmpeg->field_0x130 != 0) {
            _Error(pmpeg, RO_002AC3D8);
            pmpeg->field_0x130 = 0;
        }
    }
    switch (pmpeg->pictureStructure) {
    case 3:
        ppic = pmpeg->framePictures[2];
        break;
    case 1:
        ppic = pmpeg->topPictures[2];
        break;
    case 2:
        ppic = pmpeg->bottomPictures[2];
        break;
    default:
        ppic = pmpeg->framePictures[2];
        _Error(pmpeg, RO_002AC3F8);
        break;
    }
    int result = DecodeMpegPictureSlices(pmpeg);
    if (result != 0) {
        ppic->flags = 1;
    }
    return result;
}

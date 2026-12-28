#include "sly2.h"
#include "shd.h"
extern "C" int B_003DCFA0; /* the number of queued bitmap uploads */
extern "C" int B_003DA790;
extern "C" void *B_003DCFA8[];
extern "C" void ClearBitmapUploads(void)
{
    B_003DA790 = 0;
    B_003DCFA0 = 0;
    memset(B_003DCFA8, 0, BITMAP_UPLOAD_MAX * sizeof(void *));
}

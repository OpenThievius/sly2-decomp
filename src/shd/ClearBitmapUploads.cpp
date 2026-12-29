#include "sly2.h"
#include "shd.h"
extern "C" int g_cbitmapUpload; /* the number of queued bitmap uploads */
extern "C" int g_cslent;
extern "C" void *g_apbitmapUpload[];
extern "C" void ClearBitmapUploads(void)
{
    g_cslent = 0;
    g_cbitmapUpload = 0;
    memset(g_apbitmapUpload, 0, BITMAP_UPLOAD_MAX * sizeof(void *));
}

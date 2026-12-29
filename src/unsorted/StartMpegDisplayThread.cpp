#include "sly2.h"
#include "threadids.h"
#include "cmpeg.h"
#include "threadparam.h"
extern "C" int NewSema(int, int);
extern "C" int CreateThread(THREADPARAM *);
extern "C" int func_002355E0(int, int);
extern "C" void MpegDisplayThread();
extern CMpeg g_mpeg;
extern char B_002E5270[];
extern char B_002F6900[];
extern "C" void StartMpegDisplayThread()
{
    THREADPARAM param;
    g_mpeg.sema = NewSema(0, 1);
    g_mpeg.pbas = 0;
    memset(&param, 0, 0x30);
    param.entry = (void *)MpegDisplayThread;
    param.stack = B_002F6900;
    param.stackSize = 0x1000;
    param.globalPointer = B_002E5270;
    param.priority = 2;
    g_threadids.mpegDisplay = CreateThread(&param);
    func_002355E0(g_threadids.mpegDisplay, 0);
}

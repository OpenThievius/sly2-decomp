#include "sema.h"

extern int CreateSema(struct SEMAPARAM *param);
extern volatile int D_002C6760; // volatile-ok: libcdvd semaphore id / state flag, shared with the CD callback thread
extern volatile int D_002C6768; // volatile-ok: libcdvd semaphore id / state flag, shared with the CD callback thread
extern volatile int g_idSemaCdScmd; // volatile-ok: libcdvd semaphore id / state flag, shared with the CD callback thread
extern volatile int D_002C6770; // volatile-ok: libcdvd semaphore id / state flag, shared with the CD callback thread
extern volatile int g_fCdCommandPending; // volatile-ok: libcdvd semaphore id / state flag, shared with the CD callback thread

void InitCdSemaphores(void)
{
    struct SEMAPARAM param;

    if (D_002C6768 == -1 || g_idSemaCdScmd == -1 || D_002C6770 == -1) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = "SceCdNcmdSema";
        D_002C6768 = CreateSema(&param);
        param.option = "SceCdScmdSema";
        g_idSemaCdScmd = CreateSema(&param);
        param.option = "SceCdRcmdSema";
        D_002C6770 = CreateSema(&param);
        param.option = "SceCdCallbackSema";
        param.initCount = 0;
        D_002C6760 = CreateSema(&param);
        g_fCdCommandPending = 0;
    }
}

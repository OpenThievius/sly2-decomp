#include "streamamb.h"
#include "sdk_api.h"
extern "C" void StopStreamAmb(STREAMAMB *pamb)
{
    func_00233088(SNDDRV_ID, 2, pamb->voice, 0, 0, 0, 0);
}

#include "shdframes.h"
#include "shd_glob_api.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
extern "C" {

#ifdef __mips__
extern SHDFRAMES *g_sw_slShdframes; // g_sw.slShdframes.pvFirst
#else
#define g_sw_slShdframes (*(SHDFRAMES **)&g_sw.slShdframes)
#endif

SHDFRAMES *PshdframesOrFirst(int oid) {
    SHDFRAMES *pshdframes = PshdframesFromOid(oid);
    if (pshdframes == 0) {
        pshdframes = g_sw_slShdframes;
    }
    return pshdframes;
}
}

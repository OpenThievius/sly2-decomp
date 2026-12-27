#include "shdframes.h"
#include "shd_glob_api.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" {

#ifdef __mips__
extern SHDFRAMES *B_003E1590; // B_003DD490.slShdframes.pvFirst
#else
#define B_003E1590 (*(SHDFRAMES **)&B_003DD490.slShdframes)
#endif

SHDFRAMES *PshdframesOrFirst(int oid) {
    SHDFRAMES *pshdframes = PshdframesFromOid(oid);
    if (pshdframes == 0) {
        pshdframes = B_003E1590;
    }
    return pshdframes;
}
}

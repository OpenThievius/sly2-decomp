// SPDX-License-Identifier: GPL-3.0-or-later
// SetSndbankVolumeFactor (0x1FEA60): sets factor `ifactor` (0 to 7) of sound bank `ibank` (0 to 3), limited by g_2bbb60, in
// SNDSYSTEM::grid; factor 2 pauses the bank's emitters when it drops to 0 and continues them when it leaves 0 (bank 0: pambC, bank 1:
// the queued stream emitters, bank 2: pambStream). The bank's volume is the product of its eight factors, kept in SNDSYSTEM::mix and
// handed to the driver (x 1024) when it changes.
#include "sndsystem.h"
#ifdef __mips__
// g++ 2.95's pointer to member function: 8 bytes, the PMF record of include/pmf.h
typedef void (AMB::*PFNAMB)();
extern const PFNAMB D_002A8298; // PauseAmb (src/rodata/light-button.cpp)
extern const PFNAMB D_002A82A0; // ContinueAmb
#else
// a host's pointer to member function is 16 bytes: the constants are PMF records, called through their plain function (index -1)
#include "eopid.h"
typedef const PMF *PFNAMB;
extern const PMF D_002A8298; // PauseAmb (src/rodata/light-button.cpp)
extern const PMF D_002A82A0; // ContinueAmb
#endif

extern "C" {
float GLimitLm__FP2LMf(void *, float);
void snd_SetMasterVolume(int, int);
extern char g_2bbb60; // the limits of a volume factor (an LM)
}

// a pause or continue constant as the local holds it, and the call of one on an emitter
#ifdef __mips__
#define AMB_PMF(constant) (constant)
#define CALL_AMB_PMF(pamb, pmf) ((pamb)->*(pmf))()
#else
#define AMB_PMF(constant) (&(constant))
#define CALL_AMB_PMF(pamb, pmf) ((void (*)(void *))PfnFromPmf(pmf))(PvThisFromPmf(pmf, pamb))
#endif

extern "C" void SetSndbankVolumeFactor(SNDSYSTEM *psnd, int ibank, unsigned int ifactor, float factor)
{
    if (ifactor < 8U && ibank >= 0 && ibank < 4) {
        factor = GLimitLm__FP2LMf(&g_2bbb60, factor);
        f32 (*grid)[4] = psnd->grid;
        if (grid[ifactor][ibank] != factor) {
            if (ifactor == 2) {
                PFNAMB pmf = 0;
                if (factor == 0.0f) {
                    pmf = AMB_PMF(D_002A8298);
                } else if (grid[2][ibank] == 0.0f) {
                    pmf = AMB_PMF(D_002A82A0);
                }
                if (pmf) {
                    switch (ibank) {
                    case 0:
                        if (psnd->pambC != 0) {
                            CALL_AMB_PMF(psnd->pambC, pmf);
                        }
                        break;
                    case 1: {
                        int iamb = 0;
                        if (psnd->field_0x204 > 0) {
                            STREAMAMB **ppamb = psnd->queue;
                            do {
                                if (*ppamb != 0) {
                                    CALL_AMB_PMF(*ppamb, pmf);
                                }
                                iamb++;
                                ppamb++;
                            } while (iamb < psnd->field_0x204);
                        }
                        break;
                    }
                    case 2:
                        if (psnd->pambStream != 0) {
                            CALL_AMB_PMF(psnd->pambStream, pmf);
                        }
                        break;
                    }
                }
            }
            grid[ifactor][ibank] = factor;
            float product = 1.0f;
            for (int irow = 0; irow < 8; irow++) {
                product *= grid[irow][ibank];
            }
            int volume = (int)(product * 1024.0f);
            if ((int)(psnd->mix[ibank] * 1024.0f) != volume) {
                psnd->mix[ibank] = product;
                snd_SetMasterVolume(ibank, volume);
            }
        }
    }
}

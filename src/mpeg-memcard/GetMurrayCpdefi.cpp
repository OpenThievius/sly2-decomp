// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "clock.h"
extern "C" void GetJtCpdefi(MURRAY *, unsigned *);
extern "C" void func_00220388(void *, unsigned *);
struct JTPIPE;
struct PIPEMOTION;
extern "C" void GetJtPipeCpdefi(JTPIPE *ppipe, PIPEMOTION *pmotion);

extern "C" void GetMurrayCpdefi(MURRAY *murray, unsigned *flags)
{
    if (murray->state != MURRAYS_Stand) {
        if (murray->state != 0x10) {
            if (murray->field_0x4CC != 0)
                murray->field_0x1080 = g_2dded0.t;
        }
    }
    GetJtCpdefi(murray, flags);
    switch (murray->state) {
    case MURRAYS_Attack:
        if (murray->focusKind != 4) break;
    case MURRAYS_Flop:
    case 9:
    case 12:
        *flags |= 1;
        break;
    case MURRAYS_CarryThrow:
        func_00220388(murray->PvCarry(), flags);
        break;
    case MURRAYS_Pipe:
        GetJtPipeCpdefi((JTPIPE *)murray->PvPipe(), (PIPEMOTION *)flags);
        break;
    }
}

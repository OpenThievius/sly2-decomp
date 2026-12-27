#include "emitter.h"
extern "C" {
EMITPARAMS *func_00259330(EMITTER *, int);
EMITPARAMS *func_002593B8(EMITTER *, int);

void SetSuvSuvgk(EMITTER *emitter, int emitpk) {
    switch (emitpk) {
    case EMITPK_BLIP:
        func_00259330(emitter, 1);
        return;
    case EMITPK_RIP:
        func_002593B8(emitter, 1);
        break;
    }
}
}

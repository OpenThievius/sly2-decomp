#include "emitter.h"
extern "C" {
EMITPARAMS *PemitblipEnsureSuv(EMITTER *, int);
EMITPARAMS *PemitripEnsureSuv(EMITTER *, int);

void SetSuvSuvgk(EMITTER *emitter, int emitpk) {
    switch (emitpk) {
    case EMITPK_BLIP:
        PemitblipEnsureSuv(emitter, 1);
        return;
    case EMITPK_RIP:
        PemitripEnsureSuv(emitter, 1);
        break;
    }
}
}

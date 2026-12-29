#include "streamamb.h"
static inline int FAmbActive(AMB *pamb) { return pamb->fPending != 0 || (pamb->grf & 1) != 0; }
static inline int FAmbIdle(AMB *pamb) { return pamb->voice == 0 && !FAmbActive(pamb); }

extern "C" {
struct AMB;
void ReplayAmb(AMB *pamb);
void ReplayStreamAmb(STREAMAMB *self) {
    if (FAmbIdle(self)) {
        ReplayAmb(self);
        self->played = 0;
        self->mask = 0xF;
    }
}
}

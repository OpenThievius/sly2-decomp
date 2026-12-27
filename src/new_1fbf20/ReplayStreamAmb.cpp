#include "streamamb.h"
static inline int FAmbActive(AMB *pamb) { return pamb->fPending != 0 || (pamb->grf & 1) != 0; }
static inline int FAmbIdle(AMB *pamb) { return pamb->voice == 0 && !FAmbActive(pamb); }

extern "C" {
struct AMB;
void func_001FB0C0(AMB *pamb);
void ReplayStreamAmb(STREAMAMB *self) {
    if (FAmbIdle(self)) {
        func_001FB0C0(self);
        self->played = 0;
        self->mask = 0xF;
    }
}
}

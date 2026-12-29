#include "amb.h"
extern "C" {
void ContinueAmb(AMB *);
void SetAmbGrf(AMB *, int, int);
void OnStreamAmbQueried(int result, s64 handle) {
    AMB *pamb = (AMB *)handle;
    if (result != 0) {
        pamb->fPending = 0;
        ContinueAmb(pamb);
    } else {
        SetAmbGrf(pamb, 0x1000, 0x1000);
    }
    pamb->Release();
}
}

#include "sly.h"
extern "C" {
void ExtendSoBounds(SLY *, s128, float);
struct SO;
void UpdateSoBounds(SO *pso);
void UpdateJtBounds(SLY *jt) {
    UpdateSoBounds(jt);
    for (int i = 0; i < jt->cbounds; i++) {
        ExtendSoBounds(jt, jt->abounds[i], jt->rBounds);
    }
}
}

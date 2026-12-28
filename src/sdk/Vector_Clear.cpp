#include "cvector.h"
extern "C" {
void CAry_Free(void *);
void Vector_Clear(CVECTOR *self) {
    CAry_Free(&self->ary);
    VECTORLISTENER *node = self->plistener;
    if (node != 0) {
        do {
            node->OnClear();
            node = node->pnext;
        } while (node != 0);
    }
}
}

#include "crv.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
void InvalidateCrvCache(CRV *);
void FillCrvcCache(CRV *, int);
void RemeasureRopeSim(struct ROPESIM *);
// steer-ok: the rows are read through the helper's pointer, as retail does; written inline it scores 38
static inline QW PosCrvWorld(CRV *self, int index)
{
    const QW *rows = self->arowCurve;
    return TransformPoint(self->apos[index], rows[0], rows[1], rows[2], rows[3]);
}
void MeasureCrv(CRV *self)
{
    InvalidateCrvCache(self);
    MATRIX4 *matrix = self->PmatWorld();
    self->arowCurve[0] = matrix->row[0];
    self->arowCurve[1] = matrix->row[1];
    self->arowCurve[2] = matrix->row[2];
    self->arowCurve[3] = matrix->row[3];
    if (self->crvk == 0) {
        QW previous = PosCrvWorld(self, 0);
        float length;
        self->as[0] = length = 0.0f;
        for (int index = 1; index < self->ccv; index++) {
            QW current = PosCrvWorld(self, index);
            length += LaneX(SqrtX(SquaredLength(VectorSub(previous, current))));
            self->as[index] = length;
            previous = current;
        }
    } else {
        self->as[0] = 0.0f;
        for (int index = 0; index < self->ccv - 1; index++) {
            FillCrvcCache(self, index);
            self->as[index + 1] = self->as[index] + self->mpisamps[10];
        }
    }
    if (self->pattach != 0)
        RemeasureRopeSim(self->pattach);
}

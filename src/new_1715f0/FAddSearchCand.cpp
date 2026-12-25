// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "vu0inline.h"

struct Entry_172798 { QW pos; float heading; char pad[0xC]; };
struct Owner_172798 {
    QW source;
    char pad0[0x10 - 0x10];
    float baseHeading;
    unsigned count;
    char pad1[0x20 - 0x18];
    Entry_172798 entries[0x40];
    char pad2[0x820 - 0x20 - 0x40 * 0x20];
    QW target;
};

extern "C" {
void ConvertOffsetToSpherical(QW, float *, float *, float *);
int FCheckLm__FP2LMf(const void *, float);
float RadNormalize__Ff(float);
extern const char RO_002A53C0[];
extern const char RO_002A53C8[];

int FAddSearchCand(Owner_172798 *self)
{
    float parts[3];
    QW target = self->target;
    QW source = self->source;
    QW delta = VectorSub(target, source);
    ConvertOffsetToSpherical(delta, &parts[0], &parts[1], &parts[2]);
    float third = parts[2];
    if (FCheckLm__FP2LMf(RO_002A53C0, third) == 0)
        return 0;
    if (FCheckLm__FP2LMf(RO_002A53C8, parts[1]) == 0)
        return 0;
    unsigned index = self->count;
    if (index >= 0x40)
        return 0;
    Entry_172798 *entry = &self->entries[index];
    self->count = index + 1;
    entry->pos = self->target;
    float heading = RadNormalize__Ff(parts[0] - self->baseHeading);
    entry->heading = heading;
    if (heading < 0.0f)
        entry->heading = 6.2831855f - heading;
    return 1;
}
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct ASEG;

/* the part of SLOTSO (slotso.h, C++ only) this function reads; same offsets */
struct SLOTSOVIEW {
    u8 unknown_0x0[0x17C];
    struct {
        s32 oid;
        struct ASEG *paseg;
        s32 def;
    } aslot[6];
    u8 unknown_0x1C4[0x8];
    f32 field_0x1CC;
    f32 field_0x1D0;
};

struct SLOTSO;
void GSpeedSlotSoAseg(struct SLOTSO *pso, struct ASEG *paseg, float *pgSpeed);
struct SO;
void PostSoLoad(struct SO *pso);
void ResolveSlotSoAsegs(struct SLOTSO *pso);
void func_001B0D90(struct SLOTSO *pso);

void func_001B0D08(struct SLOTSOVIEW *pso) {
    PostSoLoad((struct SO *)pso);
    ResolveSlotSoAsegs((struct SLOTSO *)pso);
    GSpeedSlotSoAseg((struct SLOTSO *)pso, pso->aslot[1].paseg, &pso->field_0x1CC);
    GSpeedSlotSoAseg((struct SLOTSO *)pso, pso->aslot[4].paseg, &pso->field_0x1D0);
    func_001B0D90((struct SLOTSO *)pso);
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct LASER;
void BuildLaserBeams(struct LASER *plaser);
void ClipLaserBeams(struct LASER *plaser, int unused);
struct SO;
void PostSoLoad(struct SO *pso);
void func_001DEDB0(struct LASER *plaser);

void PostLoadLaser(struct LASER *laser) {
    PostSoLoad((struct SO *)laser);
    BuildLaserBeams(laser);
    func_001DEDB0(laser);
    ClipLaserBeams(laser, 0);
}

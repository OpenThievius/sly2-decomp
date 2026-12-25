/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"

struct LO;
QW PosLoWorld(struct LO *object);

/* a GLINT follows an object: its RIP is followed by the object at 0xF0 */
struct GLINT {
    struct RIP rip;
    struct LO *host;
};

/* Moves the effect to where its host object is. */
void ProjectGlintTransform(struct GLINT *effect) {
    effect->rip.posPrev = effect->rip.pos;
    effect->rip.pos = PosLoWorld(effect->host);
}

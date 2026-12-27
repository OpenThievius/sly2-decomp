#include "types.h"
#include "sly2.h"
#include "lsg.h"
#include "cg.h"
extern "C" {
s32 ClsgClipEdgeToCg(CG *pcg, QW pos0, QW pos1, s32 clsgMax, LSG *alsg, s32 grf);

/* whether the edge leaves the graph: 0 when one segment covers it from end to end */
s32 FClipEdgeToCg(CG *pcg, QW pos0, QW pos1, s32 grf) {
    LSG alsg[2];
    s32 clsg = ClsgClipEdgeToCg(pcg, pos0, pos1, 2, alsg, grf | CG_MERGE_FACES);
    s32 fClipped = 0;
    if (clsg == 0 || alsg[0].as[0] != 0.0f || alsg[0].as[1] != 1.0f) {
        fClipped = 1;
    }
    return fClipped;
}
}

#include "sly2.h"
struct Obj { u8 unknown_0x0[0x74]; int pruned; };
extern "C" int ClsgClipEdgeToObjectPruned(Obj *, int, QW, QW, int, int);
int ClsgClipEdgeToObject(Obj *self, QW a, QW b, int c, int d)
{
    return ClsgClipEdgeToObjectPruned(self, self->pruned, a, b, c, d);
}

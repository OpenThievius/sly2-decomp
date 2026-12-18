// SPDX-License-Identifier: GPL-3.0-or-later
#include "lsg.h"
struct Edge { u16 v0, v1, unknown_0x4, face; Edge *next; };
struct Node { u8 unknown_0x0[0x10]; Edge *edges; u8 unknown_0x14[4]; int flags; };
struct Entry { int a, b; Node *node; };
struct Face { u8 unknown_0x0[0x18]; s32 flags; u8 unknown_0x1C[4]; };

struct Bsp { char pad[0x94]; QW *verts; char pad98[4]; Face *faces; };
struct Ctx { u8 unknown_0x0[0x74]; void *tree; };
extern "C" {
int ClsgClipEdgeToBsp(void *, int, QW, QW, int, LSG *);
int ClsgClipSoBspEdges(int unused, Ctx *ctx, Bsp *bsp, int count, Entry *entries, int limit, LSG *out) {
    int marked = 0;
    int total = 0;
    QW *verts = bsp->verts;
    Face *faces = bsp->faces;
    int index;
    for (index = count; --index >= 0; )
        entries[index].node->flags |= 1;
    for (index = count; --index >= 0; ) {
        Node *node = entries[index].node;
        int flags = node->flags;
        if ((flags & 1) != 0) if ((flags & 2) == 0) {
            Edge *edge = node->edges;
            node->flags = flags | 2;
            if (edge != 0) {
                do {
                    if (((faces[edge->face].flags ^ 1) & 1) == 0) {
                        total += ClsgClipEdgeToBsp(ctx->tree, 0x7FFFFFFF, verts[edge->v0], verts[edge->v1], limit - total, out + total);
                        for (; marked < total; marked++)
                            out[marked].pedge = edge;
                    }
                    edge = edge->next;
                } while (edge != 0);
            }
        }
    }
    for (index = count; --index >= 0; )
        entries[index].node->flags &= ~3;
    return total;
}
}

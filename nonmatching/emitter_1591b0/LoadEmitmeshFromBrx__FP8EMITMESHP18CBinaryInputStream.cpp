/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "emitmesh.h"
#include "alloc.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CBinaryInputStream;
extern "C" {
int U16Read__18CBinaryInputStream(CBinaryInputStream *);
float F32Read__18CBinaryInputStream(CBinaryInputStream *);
void ReadVector__18CBinaryInputStreamP6VECTOR(CBinaryInputStream *, VECTOR *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *PvAllocSwClearImpl__Fi(ALLOCREQ *);
extern QW g_2a2dc0;
}
extern "C" void LoadEmitmeshFromBrx__FP8EMITMESHP18CBinaryInputStream(EMITMESH *mesh, CBinaryInputStream *stream)
{
    ALLOCREQ request;
    mesh->vertexCount = U16Read__18CBinaryInputStream(stream);
    request.cb = mesh->vertexCount * sizeof(QW);
    request.cbAlign = 0x10;
    mesh->vertices = (QW *)PvAllocSwImpl__Fi(&request);
    request.cb = mesh->vertexCount * sizeof(QW);
    request.cbAlign = 0x10;
    mesh->normals = (QW *)PvAllocSwClearImpl__Fi(&request);
    int i;
    for (i = 0; i < mesh->vertexCount; ++i)
        ReadVector__18CBinaryInputStreamP6VECTOR(stream, (VECTOR *)&mesh->vertices[i]);
    mesh->faceCount = U16Read__18CBinaryInputStream(stream);
    request.cb = mesh->faceCount * sizeof(EMITFACE);
    request.cbAlign = 0x10;
    mesh->faces = (EMITFACE *)PvAllocSwImpl__Fi(&request);
    mesh->area = 0.0f;
    for (int f = 0; f < mesh->faceCount; ++f) {
        EMITFACE *face = &mesh->faces[f];
        for (i = 0; i < 3; ++i)
            face->vertex[i] = U16Read__18CBinaryInputStream(stream);
        face->area = F32Read__18CBinaryInputStream(stream);
        mesh->area += face->area;
        QW a = mesh->vertices[face->vertex[0]];
        QW b = mesh->vertices[face->vertex[1]];
        QW c = mesh->vertices[face->vertex[2]];
        QW normal = CrossProduct(VectorSub(b, a), VectorSub(c, a));
        for (i = 0; i < 3; ++i) {
            int index = face->vertex[i];
            mesh->normals[index] = VectorAdd(mesh->normals[index], normal);
        }
    }
    ReadVector__18CBinaryInputStreamP6VECTOR(stream, (VECTOR *)&mesh->center);
    for (i = 0; i < mesh->vertexCount; ++i) {
        QW length = SqrtX(SquaredLength(mesh->normals[i]));
        if (LaneX(length) < 0.0001f)
            mesh->normals[i] = g_2a2dc0;
        else
            mesh->normals[i] = ScaleByReciprocalX(mesh->normals[i], length);
    }
}

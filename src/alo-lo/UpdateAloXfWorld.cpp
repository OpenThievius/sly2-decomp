// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "vu0inline.h"
#include "xf.h"

extern "C" {
extern const MATRIX4 RO_002A2D30; /* the identity matrix */
void func_0022FA20(ALO *);

void UpdateAloXfWorld(ALO *palo)
{
    if (palo->cxf > 0) {
        XF *pxf = palo->axf;
        XF *pxfLast = pxf + palo->cxf - 1;
        register QW parentX asm("vf1");  // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input, the parent's world matrix
        register QW parentY asm("vf2");  // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input
        register QW parentZ asm("vf3");  // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input
        register QW parentPos asm("vf4"); // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input
        register QW matX asm("vf5");     // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input (local matrix) and result (world matrix)
        register QW matY asm("vf6");     // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input and result
        register QW matZ asm("vf7");     // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input and result
        register QW matPos asm("vf8");   // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 input and result
        QW nextX, nextY, nextZ, nextPos;
        QW nextParentX, nextParentY, nextParentZ, nextParentPos;

        if (pxf->pxfParent) {
            parentX = pxf->pxfParent->matWorld.row[0];
            parentY = pxf->pxfParent->matWorld.row[1];
            parentZ = pxf->pxfParent->matWorld.row[2];
            parentPos = pxf->pxfParent->matWorld.row[3];
        } else {
            parentX = RO_002A2D30.row[0];
            parentY = RO_002A2D30.row[1];
            parentZ = RO_002A2D30.row[2];
            parentPos = RO_002A2D30.row[3];
        }
        matX = pxf->mat.row[0];
        matY = pxf->mat.row[1];
        matZ = pxf->mat.row[2];
        matPos = pxf->mat.row[3];

        while (pxf <= pxfLast) {
            asm volatile("vcallms 0x60" : : "j"(parentX), "j"(parentY), "j"(parentZ), "j"(parentPos), "j"(matX), "j"(matY), "j"(matZ), "j"(matPos)); // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 call
            if (pxf < pxfLast) {
                XF *pxfNextParent = pxf[1].pxfParent;
                if (pxfNextParent != pxf) {
                    nextParentX = pxfNextParent->matWorld.row[0];
                    nextParentY = pxfNextParent->matWorld.row[1];
                    nextParentZ = pxfNextParent->matWorld.row[2];
                    nextParentPos = pxfNextParent->matWorld.row[3];
                }
                nextX = pxf[1].mat.row[0];
                nextY = pxf[1].mat.row[1];
                nextZ = pxf[1].mat.row[2];
                nextPos = pxf[1].mat.row[3];
            }
            if (pxf->pxfParent) {
                int generation = pxf->pxfParent->generation;
                if (pxf->generation < generation) {
                    pxf->generation = generation;
                }
            }
            int status;
            asm volatile("cfc2.i %0, $vi0" : "=r"(status), "=j"(matX), "=j"(matY), "=j"(matZ), "=j"(matPos)); // vcallms-abi-ok: 0x22FAA0 microprogram 0x60 result read
            pxf->matWorld.row[0] = matX;
            pxf->matWorld.row[1] = matY;
            pxf->matWorld.row[2] = matZ;
            pxf->matWorld.row[3] = matPos;
            if (pxf[1].pxfParent != pxf) {
                parentX = nextParentX;
                parentY = nextParentY;
                parentZ = nextParentZ;
                parentPos = nextParentPos;
            } else {
                parentX = matX;
                parentY = matY;
                parentZ = matZ;
                parentPos = matPos;
            }
            pxf++;
            matX = nextX;
            matY = nextY;
            matZ = nextZ;
            matPos = nextPos;
        }
    }
    func_0022FA20(palo);
}
}

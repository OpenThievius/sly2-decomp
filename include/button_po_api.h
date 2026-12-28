/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_BUTTON_PO_API_H
#define SLY2_BUTTON_PO_API_H

struct LEVELID;
struct SAVEPATH;

extern "C" {
LEVELID *PdescFromLevelRow(int irow);
void SetEyesClosedByOid(void *psw, int oidAlo, int oidEyes, void *ploContext, void *ploUnused, float u);
SAVEPATH *PsavepathFromLevelRow(int irow);
}

#endif

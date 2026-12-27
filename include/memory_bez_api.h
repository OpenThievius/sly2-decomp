/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_MEMORY_BEZ_API_H
#define SLY2_MEMORY_BEZ_API_H

extern "C" {
void EvaluateBezierFloat(float dtSeg, float tSeg, float svt, float g0, float gSlope0, float g1, float gSlope1, float *pg, float *pdg);
}

#endif

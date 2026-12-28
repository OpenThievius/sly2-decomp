// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
extern "C" void SetCmMat(struct CM *pcm, struct MATRIX4 *pmat);
void SetCmMatOption(struct CM *pcm, struct MATRIX4 *pmat) {
    SetCmMat(pcm, pmat);
}
}

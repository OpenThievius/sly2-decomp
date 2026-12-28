// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
void SetCmMat(struct CM *pcm, struct MATRIX4 *pmat);
void func_00256278(struct CM *pcm, struct MATRIX4 *pmat) {
    SetCmMat(pcm, pmat);
}
}

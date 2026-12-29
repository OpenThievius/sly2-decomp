/* SPDX-License-Identifier: GPL-3.0-or-later */
struct ROGWINDOW;
struct RTALO;
struct ROGWINDOW;
struct RTALO;
struct ROGWINDOW *RtAlo_Show(struct RTALO *alo);

void RtAlo_Show_thunk(struct RTALO *prtalo) {
    RtAlo_Show(prtalo);
}

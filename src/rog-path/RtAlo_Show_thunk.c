/* SPDX-License-Identifier: GPL-3.0-or-later */
struct ROGWINDOW;
struct RTALO;
struct ROGWINDOW *func_001BEB28(struct RTALO *prtalo);

void RtAlo_Show_thunk(struct RTALO *prtalo) {
    func_001BEB28(prtalo);
}

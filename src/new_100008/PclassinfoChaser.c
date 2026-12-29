/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoChaser;

CLASSINFO *PclassinfoChaser(void) {
    return &g_classinfoChaser;
}

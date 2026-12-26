#include "laser.h"
/* SPDX-License-Identifier: GPL-3.0-or-later */
extern "C" void func_001DE3D8(LASER *plaser, int v) { unsigned n = plaser->coid; if (n < 7) { plaser->aoid[n] = v; plaser->coid = n + 1; } }

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "laser.h"
extern "C" void AddLaserFilterCid(LASER *plaser, int cid) { unsigned index = plaser->ccid; if (index < 7) { plaser->acid[index] = cid; plaser->ccid = index + 1; } }

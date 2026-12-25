/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "acrc.h"

struct BufferedStream;

void ReadBufferedStreamBytes(struct BufferedStream *pbis, int size, void *destination); /* extern */

void LoadAcrcFromBrx(struct ACRC *pacrc, struct BufferedStream *pbis) {
    ReadBufferedStreamBytes(pbis, 0xC, pacrc->pos);
}

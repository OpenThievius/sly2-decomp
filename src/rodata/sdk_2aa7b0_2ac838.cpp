// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2AC838-0X2AC864, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "mpeg.h"

struct MpegHandlerTable {
    void (*handlers[11])(MPEGDEC *);
};

extern "C" {
void func_002540A0(MPEGDEC *);
void func_00253E68(MPEGDEC *);
void func_00254678(MPEGDEC *);
void func_00253FA8(MPEGDEC *);
void func_00254708(MPEGDEC *);
void func_00254090(MPEGDEC *);
void func_002547A0(MPEGDEC *);
void func_002540B0(MPEGDEC *);
void func_00254298(MPEGDEC *);
void func_002542A8(MPEGDEC *);
}

// data-ok: typed from func_002542B8 (the handlers of the extension codes), retail's bytes at 0X2AC838
extern const MpegHandlerTable D_002AC838 = {{
    func_002540A0,
    func_00253E68,
    func_00254678,
    func_00253FA8,
    func_00254708,
    func_00254090,
    func_002540A0,
    func_002547A0,
    func_002540B0,
    func_00254298,
    func_002542A8,
}};

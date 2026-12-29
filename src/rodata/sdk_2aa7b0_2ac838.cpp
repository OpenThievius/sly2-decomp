// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2AC838-0X2AC864, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "mpeg.h"

struct MpegHandlerTable {
    void (*handlers[11])(MPEGDEC *);
};

extern "C" {
void func_002540A0(MPEGDEC *);
void _sequenceExtension(MPEGDEC *);
void _sequenceDisplayExtension(MPEGDEC *);
void _quantMatrixExtension(MPEGDEC *);
void _copyrightExtension(MPEGDEC *);
void func_00254090(MPEGDEC *);
void _pictureDisplayExtension(MPEGDEC *);
void _pictureCodingExtension(MPEGDEC *);
void func_00254298(MPEGDEC *);
void func_002542A8(MPEGDEC *);
}

// data-ok: typed from _extensionAndUserData (the handlers of the extension codes), retail's bytes at 0X2AC838
extern const MpegHandlerTable g_mpegExtensionHandlers = {{
    func_002540A0,
    _sequenceExtension,
    _sequenceDisplayExtension,
    _quantMatrixExtension,
    _copyrightExtension,
    func_00254090,
    func_002540A0,
    _pictureDisplayExtension,
    _pictureCodingExtension,
    func_00254298,
    func_002542A8,
}};

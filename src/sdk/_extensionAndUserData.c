// SPDX-License-Identifier: GPL-3.0-or-later
#include "mpeg.h"
typedef MPEGDEC MpegContext;
u32 PeekIpuBits(MpegContext *, int);
u32 GetIpuBits(MpegContext *, int);
void func_002544C0(MpegContext *, int);
void func_00254620(MpegContext *);
void AlignIpuByte(MpegContext *);
void func_002540A0(MpegContext *);
void _sequenceExtension(MpegContext *);
void _sequenceDisplayExtension(MpegContext *);
void _quantMatrixExtension(MpegContext *);
void _copyrightExtension(MpegContext *);
void func_00254090(MpegContext *);
void _pictureDisplayExtension(MpegContext *);
void _pictureCodingExtension(MpegContext *);
void func_00254298(MpegContext *);
void func_002542A8(MpegContext *);
typedef struct { void (*handlers[11])(MpegContext *); } MpegHandlerTable;
extern const MpegHandlerTable g_mpegExtensionHandlers;
void _extensionAndUserData(MpegContext *context) {
    MpegHandlerTable table = g_mpegExtensionHandlers;
    u32 code;
    u32 index;
    AlignIpuByte(context);
    while (PeekIpuBits(context, 0x18) != 1 && context->field_0x878 == 0) {
        func_002544C0(context, 8);
    }
    while ((code = PeekIpuBits(context, 0x20)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            func_00254620(context);
            index = GetIpuBits(context, 4);
            index = index > 10 ? 0 : index;
            table.handlers[index](context);
            AlignIpuByte(context);
            while (PeekIpuBits(context, 0x18) != 1 && context->field_0x878 == 0) {
                func_002544C0(context, 8);
            }
        } else {
            func_00254620(context);
            AlignIpuByte(context);
            while (PeekIpuBits(context, 0x18) != 1 && context->field_0x878 == 0) {
                func_002544C0(context, 8);
            }
        }
    }
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The scope of the allocator stack: what PvAllocStack takes between the two calls is released by the second. They are a class's
   constructor (0x1AE478) and destructor (0x1AE4A0), here under their C names for the sources that pass a frame of their own; the
   constructor returns its argument, as every g++ 2.95 constructor does, and callers ignore it. The destructor's second argument
   is g++'s in-charge flag: 2 for an object on the stack, bit 0 frees the memory too. C and C++. */
#ifndef SLY2_STACKFRAME_H
#define SLY2_STACKFRAME_H
/* a frame on the stack (FFindSurfaceAlongUp, func_0017D608, FTraceDprizeGround) */
struct CSTACKFRAME {
    unsigned char unknown_0x0[0x10];
};
#ifdef __cplusplus
extern "C" {
#endif
void *CStackFrame_Construct(void *pframe);
void CStackFrame_Destructor(void *pframe, int fInCharge);
#ifdef __cplusplus
}
#endif
#endif

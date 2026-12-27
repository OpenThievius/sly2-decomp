// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: registers the global object D_002C8934 with the slot-heap pool at 0x452080 (RegisterGlobalObject), as a tail call.
// Built as C with Sony's ee-gcc 2.9: the call is a sibling call (`j`).
#ifdef __cplusplus
extern "C" {
#endif
extern char D_002C8934[];
extern char B_00452080[];
void RegisterGlobalObject(void *, void *);
void func_00254ED8(void)
{
    RegisterGlobalObject(D_002C8934, B_00452080);
}
#ifdef __cplusplus
}
#endif

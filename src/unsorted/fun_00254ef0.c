// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: unregisters the global object D_002C8934 (__deregister_frame_info unlinks the node keyed by its address), as a tail call.
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Node_23FE00 Node_23FE00;
extern void *D_002C8934[3];
Node_23FE00 *__deregister_frame_info(int key);
void func_00254EF0(void)
{
    __deregister_frame_info((int)D_002C8934);
}
#ifdef __cplusplus
}
#endif

// SPDX-License-Identifier: GPL-3.0-or-later
// Behaviour: unregisters the global object D_002C8934 (func_0023FE00 unlinks the node keyed by its address), as a tail call.
// Exact only as C with Sony's ee-gcc 2.9 (sibling call `j`), like its neighbour func_00254ED8.
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Node_23FE00 Node_23FE00;
extern void *D_002C8934[3];
Node_23FE00 *func_0023FE00(int key);
void func_00254EF0(void)
{
    func_0023FE00((int)D_002C8934);
}
#ifdef __cplusplus
}
#endif

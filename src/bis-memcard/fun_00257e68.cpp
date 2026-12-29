// SPDX-License-Identifier: GPL-3.0-or-later
/* points *ppnode at a counted node (its count is its first word) and counts the new holder */
extern "C" void func_00257E68(void* ppnode, void* pnode)
{
    if (pnode != 0) {
        *(int*)pnode += 1;
    }
    *(void**)ppnode = pnode;
}

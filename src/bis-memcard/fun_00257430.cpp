// SPDX-License-Identifier: GPL-3.0-or-later
/* points *ppnode at a counted node (its count is its first word) and counts the new holder */
extern "C" void func_00257430(int** ppnode, int* pnode)
{
    if (pnode != 0)
        *pnode = *pnode + 1;
    *ppnode = pnode;
}

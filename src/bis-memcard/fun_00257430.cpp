// SPDX-License-Identifier: GPL-3.0-or-later
/* points *ppcref at a counted node (its count is its first word) and counts the new holder */
void func_00257430(int** ppcref, int* pcref)
{
    if (pcref != 0)
        *pcref = *pcref + 1;
    *ppcref = pcref;
}

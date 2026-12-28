// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" void func_00257058(unsigned int **ppDestination, unsigned int *pSource)
{
    if (pSource != 0) {
        *pSource += 1;
    }
    *ppDestination = pSource;
}

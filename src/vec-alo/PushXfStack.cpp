// SPDX-License-Identifier: GPL-3.0-or-later
extern int g_cpxfStack;
extern int g_apxfStack[];
extern "C" void PushXfStack(int pxf)
{
    g_apxfStack[g_cpxfStack++] = pxf;
}

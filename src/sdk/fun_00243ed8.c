/* SPDX-License-Identifier: GPL-3.0-or-later */
extern int D_002C8358;
int iSignalSema(int);

/* the end callback sceMcOpen and its siblings pass to sceSifCallRpc */
void func_00243ED8(void *data)
{
    iSignalSema(D_002C8358);
}

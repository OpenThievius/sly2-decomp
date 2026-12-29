/* SPDX-License-Identifier: GPL-3.0-or-later */
extern int g_idSemaMcCallback;
int iSignalSema(int);

/* the end callback sceMcOpen and its siblings pass to sceSifCallRpc */
void SignalMemcardEnd(void *data)
{
    iSignalSema(g_idSemaMcCallback);
}

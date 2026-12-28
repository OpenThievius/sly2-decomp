// SPDX-License-Identifier: GPL-3.0-or-later
#include "ctextbox.h"
/* a colour word copied without alignment */
typedef struct { char b[4]; } Unaligned4 __attribute__((packed));
extern "C" void CTextBox_SetTextColor(void *ptextbox, void *prgba)
{
    Unaligned4 *psrc = (Unaligned4 *)prgba;
    Unaligned4 *pdst = (Unaligned4 *)((CTextBox *)ptextbox)->rgba;
    *pdst = *psrc;
}

// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef __mips__
#include <string.h> /* host: the PS2 build calls strcpy undeclared */
#endif
char* BindTextConstant(char* pchzDest, char* pchzText) {
    return strcpy(pchzDest, pchzText);
}

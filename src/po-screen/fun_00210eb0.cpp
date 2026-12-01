// 0x210EB0 BindTextConstant
#ifndef __mips__
#include <string.h> /* host: retail calls strcpy undeclared */
#endif
char* BindTextConstant(char* pchzDest, char* pchzText) {
    return strcpy(pchzDest, pchzText);
}
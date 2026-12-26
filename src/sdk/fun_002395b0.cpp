#include "types.h"
extern "C" {
void RFU116_SetSyscall(s32, s32);
s32 func_00239598(s32, s32, void *);
extern u32 D_002C4AA0;
extern s32 D_002C4AA8[];
extern char func_00239558[];
extern char func_00239518[];
void func_002395B0(void) {
    s32 copyEntry;
    s32 findAddressEntry;
    u32 tableFromCopy;
    u32 tableFromFindAddress;
    RFU116_SetSyscall(D_002C4AA8[0], D_002C4AA8[1]);
    RFU116_SetSyscall(D_002C4AA8[2], D_002C4AA8[3]);
    findAddressEntry = func_00239598(0x80000000, 0x80080000, func_00239558);
    tableFromFindAddress = findAddressEntry - 0x20C;
    copyEntry = func_00239598(0x80000000, 0x80080000, (func_00239518 + 8));
    tableFromCopy = copyEntry - 0x168;
    while (tableFromFindAddress != tableFromCopy) {
        if (tableFromFindAddress < tableFromCopy) {
            findAddressEntry = func_00239598(findAddressEntry + 4, 0x80080000, func_00239558);
            tableFromFindAddress = findAddressEntry - 0x20C;
        } else {
            copyEntry = func_00239598(copyEntry + 4, 0x80080000, (func_00239518 + 8));
            tableFromCopy = copyEntry - 0x168;
        }
    }
    D_002C4AA0 = tableFromFindAddress;
}
}

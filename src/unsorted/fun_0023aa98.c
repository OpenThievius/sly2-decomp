// SPDX-License-Identifier: GPL-3.0-or-later
struct TARGETVIEW {
    unsigned char unknown_0x0[0x1C];
    int *aslot;
};
void func_0023AA98(int *source, struct TARGETVIEW *target)
{
    target->aslot[source[4]] = source[5];
}

// SPDX-License-Identifier: GPL-3.0-or-later
struct TARGETVIEW {
    unsigned char unknown_0x0[0x1C];
    int *aslot;
};
void _set_sreg(int *source, struct TARGETVIEW *target)
{
    target->aslot[source[4]] = source[5];
}

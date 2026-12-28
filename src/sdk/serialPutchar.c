// SPDX-License-Identifier: GPL-3.0-or-later
extern int kputchar(int ch);
void serialPutchar(int ch) {
    if (ch == 10) {
        kputchar(13);
        kputchar(10);
        return;
    }
    kputchar(ch);
}

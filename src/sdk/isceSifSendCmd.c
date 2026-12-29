// SPDX-License-Identifier: GPL-3.0-or-later
extern int _sceSifSendCmd(int, int, int, int, int, int, int);
int isceSifSendCmd(int first, int second, int third, int fourth, int fifth, int sixth) {
    return _sceSifSendCmd(first, 1, second, third, fourth, fifth, sixth);
}

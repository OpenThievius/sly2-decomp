// SPDX-License-Identifier: GPL-3.0-or-later
extern int GetIpuBits(int, int);
extern void _motionVector(int, int *, int, int, int, int, int, int);

void _motionVectors(int context, int *words, int argument2, int *table, int index, int mode, int flagA, int argument7,
                   int argument8, int argument9, int argument10)
{
    if (mode == 1) {
        if (flagA == 0 && argument9 == 0) {
            table[index + 2] = table[index] = GetIpuBits(context, 1);
        }
        _motionVector(context, &words[index * 2], argument2, argument7, argument8, argument9, argument10, 0);
        words[index * 2 + 4] = words[index * 2];
        words[index * 2 + 5] = words[index * 2 + 1];
        return;
    }
    table[index] = GetIpuBits(context, 1);
    _motionVector(context, &words[index * 2], argument2, argument7, argument8, argument9, argument10, 0);
    table[index + 2] = GetIpuBits(context, 1);
    _motionVector(context, &words[index * 2 + 4], argument2, argument7, argument8, argument9, argument10, 0);
}

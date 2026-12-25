#include "sly2.h"
extern const char D_002C40C8[]; // the digits 0 to 9, then a to f
void CopyAb(void *, void *, unsigned int);

// Writes the value in the radix (built from the end of the buffer, then moved to its start) and gives the digit count.
int CchAchFromUl(char *buffer, int size, u64 value, unsigned int radix)
{
    char *end = buffer + size;
    char *cursor = end;
    do {
        cursor--;
        *cursor = D_002C40C8[value % radix];
        value = value / radix;
        if (value == 0) break;
    } while (buffer <= cursor);
    int count = (int)(end - cursor);
    if (count != 0 && buffer < cursor)
        CopyAb(buffer, cursor, count);
    return count;
}

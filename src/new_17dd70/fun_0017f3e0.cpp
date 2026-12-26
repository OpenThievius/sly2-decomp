#include "pzo_hide.h"
void func_0017F3E0(void *unused, int count, ANIMENTRY *pentry)
{
    if (count > 0)
    {
        do
        {
            pentry->oid = -1;
            pentry++;
        } while (--count != 0);
    }
}

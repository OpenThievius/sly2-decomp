#include "sly2.h"
struct SORTKEY { u8 unknown_0x0[0x10]; f32 key; };
extern "C" int func_00172888(SORTKEY *a, SORTKEY *b)
{
    return a->key < b->key;
}

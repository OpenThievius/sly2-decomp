#include "types.h"
extern "C" {
struct FreeEntry_23A228 { FreeEntry_23A228 *f_0; int f_4; int f_8; int f_c; int f_10; int f_14; s64 f_18; int f_20; int f_24; int f_28; };
struct Pool_23A228 { u8 unknown_0x0[0xC]; int f_c; int f_10; FreeEntry_23A228 *f_14; };
extern Pool_23A228 D_002C5A30;
s32 func_0023A228(void) {
    Pool_23A228 *pool;
    FreeEntry_23A228 *entry;
    FreeEntry_23A228 *nextEntry;
    s32 result;
    pool = &D_002C5A30;
    entry = pool->f_14;
    if (entry == 0) {
        return 0x80008005;
    }
    result = (s32) entry << 4;
    nextEntry = entry->f_0;
    pool->f_10 = pool->f_10 + 1;
    entry->f_28 = 0;
    entry->f_c = 0;
    pool->f_14 = nextEntry;
    entry->f_18 = 0;
    pool->f_c = pool->f_c + 1;
    entry->f_8 = ((pool->f_c * 2) & 0x3FE) | 1;
    return result | entry->f_8;
}
}

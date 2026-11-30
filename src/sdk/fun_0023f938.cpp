#include "types.h"
#include "ehframe.h"
extern "C" {
extern const char RO_002AB220[];
extern const char RO_002AB228[];
s32 func_002401D8(const char *, const char *);
u8 *func_0023F240(u8 *, s32 *);
u8 *func_0023F288(u8 *, s32 *);
u32 strlen(const char *);
}

struct CieState {
    const char *augmentation;
    s32 field4;
    s32 field8;
    s32 fieldC;
    s32 field10;
};

struct UnalignedWord {
    s32 value __attribute__((packed));
};

extern "C" uptr func_0023F938(EHFDE *arg0, CieState *arg1) {
    s32 nestedLength;
    uptr result;
    u8 *end;
    u8 *cursor;
    arg1->augmentation = (const char *)arg0 - arg0->cieOffset + 13;
    if (func_002401D8(arg1->augmentation, RO_002AB220) != 0 && func_002401D8(arg1->augmentation, RO_002AB228) != 0 && *(s8 *)arg1->augmentation != 0x7A) {
        result = 0;
    } else {
        end = (u8 *)arg1->augmentation + strlen(arg1->augmentation);
        cursor = end + 1;
        if (func_002401D8(arg1->augmentation, RO_002AB228) == 0) {
            arg1->field4 = ((UnalignedWord *)cursor)->value;
            cursor = end + 5;
        } else {
            arg1->field4 = 0;
        }
        cursor = func_0023F288(func_0023F240(cursor, &arg1->field8), &arg1->fieldC);
        arg1->field10 = *cursor;
        cursor++;
        if (*(s8 *)arg1->augmentation == 0x7A) {
            cursor = func_0023F240(cursor, &nestedLength) + nestedLength;
        }
        result = (uptr)cursor;
    }
    return result;
}

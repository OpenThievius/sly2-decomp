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

extern "C" uptr func_0023F938(EHFDE *fde, CieState *cie) {
    s32 nestedLength;
    uptr result;
    u8 *end;
    u8 *cursor;
    cie->augmentation = (const char *)fde - fde->cieOffset + 13;
    if (func_002401D8(cie->augmentation, RO_002AB220) != 0 && func_002401D8(cie->augmentation, RO_002AB228) != 0 && *(s8 *)cie->augmentation != 0x7A) {
        result = 0;
    } else {
        end = (u8 *)cie->augmentation + strlen(cie->augmentation);
        cursor = end + 1;
        if (func_002401D8(cie->augmentation, RO_002AB228) == 0) {
            cie->field4 = ((UnalignedWord *)cursor)->value;
            cursor = end + 5;
        } else {
            cie->field4 = 0;
        }
        cursor = func_0023F288(func_0023F240(cursor, &cie->field8), &cie->fieldC);
        cie->field10 = *cursor;
        cursor++;
        if (*(s8 *)cie->augmentation == 0x7A) {
            cursor = func_0023F240(cursor, &nestedLength) + nestedLength;
        }
        result = (uptr)cursor;
    }
    return result;
}

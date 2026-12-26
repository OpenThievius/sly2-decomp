#include "types.h"
#include "mpeg.h"

typedef struct {
    int field0;
    int field4;
    int field8;
    int fieldC;
    int field10;
    int field14;
    int field18;
    int field1C;
} SliceResult;

unsigned func_00252230(MPEGDEC *, int);
int func_00252148(MPEGDEC *, int);
void func_002544C0(MPEGDEC *, int);
void func_00254620(MPEGDEC *);
void func_00254628(MPEGDEC *);
int func_00251CE8(MPEGDEC *);
void func_0024FA90(MPEGDEC *, const char *, int);
void func_0024FA38(MPEGDEC *, const char *);

int func_00253518(MPEGDEC *context, int unused, int *firstRow, int *rowCount, SliceResult *result)
{
    int code;
    int count;

    context->field_0x12C = 0;
    func_00254628(context);
    while (func_00252230(context, 0x18) != 1 && context->field_0x878 == 0) {
        func_002544C0(context, 8);
    }
    code = func_00252230(context, 0x20);
    if ((unsigned)(code - 0x101) >= 0xAF) {
        func_0024FA90(context, "slice_start_code(0x%08x) out of range", code);
        return 2;
    }
    func_00254620(context);
    context->quantizerScaleCode = func_00252148(context, 5);
    if (func_00252148(context, 1) != 0) {
        func_00252148(context, 1);
        func_002544C0(context, 7);
        while (func_00252148(context, 1) != 0) {
            func_002544C0(context, 8);
        }
    }
    count = func_00251CE8(context);
    *rowCount = count;
    if (context->field_0x12C != 0) {
        func_0024FA38(context, "_sceMpegSliceA0(): error happens");
        return 1;
    }
    *firstRow = ((code & 0xFF) - 1) * context->width + count - 1;
    *rowCount = 1;
    context->resetDcPredictor = 1;
    result->field14 = 0;
    result->field10 = 0;
    result->field4 = 0;
    result->field0 = 0;
    result->field1C = 0;
    result->field18 = 0;
    result->fieldC = 0;
    result->field8 = 0;
    return 0;
}

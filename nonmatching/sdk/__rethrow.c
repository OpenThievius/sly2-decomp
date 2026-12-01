// SPDX-License-Identifier: GPL-3.0-or-later
typedef struct FrameState {
    void *cfa;
    int pad4;
    long registers[0x5D];
} FrameState;

typedef struct ExceptionContext {
    void *handlerLabel;
    void **handlerChain;
    void *info;
    void *tableIndex;
} ExceptionContext;

extern ExceptionContext *(*D_002C60BC)(void);
void __terminate(void);
FrameState *func_0023FE78(void *pc, FrameState *udata);
void *throw_helper(ExceptionContext *context, void *pc, FrameState *myUdata, FrameState **udataPointer);
void *memcpy(void *destination, const void *source, unsigned int size);

void __rethrow(int index)
{
    ExceptionContext *context = (*D_002C60BC)();
    void *pc;
    void *handler;
    int offset;
    FrameState currentState;
    FrameState myState;
    FrameState *myUdata = &myState;
    FrameState *udata = &currentState;

    context->tableIndex = (void *)index;
    if (!context->info) {
        __terminate();
    }
label:
    udata = func_0023FE78(&&label, udata);
    if (!udata) {
        __terminate();
    }
    udata->cfa = __builtin_dwarf_cfa();
    memcpy(myUdata, udata, sizeof(*udata));
    __builtin_unwind_init();
    pc = (char *)__builtin_return_address(0) - 1;
    handler = throw_helper(context, pc, myUdata, &udata);
    offset = (char *)udata->cfa - (char *)myUdata->cfa;
    __builtin_eh_return((void *)context, offset, handler);
}

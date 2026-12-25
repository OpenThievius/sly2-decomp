// SPDX-License-Identifier: GPL-3.0-or-later
/* The compiler's exception runtime (libgcc) written as C (ruled 2026-12-25, as __throw and __rethrow). */
#include "types.h"

/* How a register of an unwound frame is found: in the frame at an offset, or in another register (get_reg_addr) */
enum { REGISTER_UNSAVED = 0, REGISTER_IN_FRAME = 1, REGISTER_IN_REGISTER = 2 };
enum { FRAME_REGISTER_COUNT = 79 };
#define NEW_EXCEPTION_MODEL 0xFFFFFFFE

/* the state of one frame as the unwinder rebuilds it (next_stack_level fills it, get_reg_addr and copy_reg read it) */
typedef struct FrameState {
    int frameAddress;
    int *exceptionTable;                /* 0x04: its first word tells the exception model */
    int frameOffset;                    /* 0x08 */
    s64 argumentsSize;                  /* 0x10 */
    s64 registerOrOffset[80];           /* 0x18 */
    u16 frameRegister;                  /* 0x298 */
    u16 returnAddressColumn;            /* 0x29A */
    s8 saved[80];                       /* 0x29C: REGISTER_... of each register */
} FrameState;
typedef struct ExceptionContext {
    int handler;
    int field04;
    int exceptionInfo;                  /* 0x08 */
    int rethrowTableIndex;              /* 0x0C: not 0 when the exception is thrown again */
} ExceptionContext;
void __terminate(void);
void __unwinding_cleanup(void);
void copy_reg(int registerNumber, FrameState *source, FrameState *destination);
int find_exception_handler(int pc, int *table, int exceptionInfo, int rethrow, int *cleanup);
int old_find_exception_handler(int pc, int *table);
s64 *get_reg_addr(u16 registerNumber, FrameState *state, FrameState *calleeState);
FrameState *next_stack_level(int pc, FrameState *state, FrameState *callerState);

static inline int ReturnAddress(FrameState *state, FrameState *calleeState)
{
    return (int)*get_reg_addr(state->returnAddressColumn, state, calleeState);
}

/* 1 when a register is in a register window; this CPU has none. Ruled 2026-12-25 for throw_helper
   (source:sly1-decomp RegisterInWindow) */
static inline int RegisterInWindow(int registerNumber, FrameState *state)
{
    return 0;
}

/* Finds the handler of a thrown exception: walks up the frames from *pstate until one has a handler for it. A cleanup found on the way is run
   first only when a real handler follows (the first one is remembered); with no handler at all the program ends. Then walks the same frames
   again from the thrower's state, copying the registers each one saved into it, and leaves the state of the last frame in *pstate. */
int throw_helper(ExceptionContext *context, int pc, FrameState *throwerState, FrameState **pstate)
{
    FrameState *state = *pstate;
    FrameState scratch;
    FrameState *calleeState = &scratch;
    int throwPc = pc;
    int handler = 0;
    int cleanupHandler;
    int cleanupPc;
    FrameState cleanupState;
    int newModel;
    int cleanup = 0;
    int onlyCleanup = 0;
    int rethrow = 0;
    int cleanupSaved = 0;
    int exceptionInfo = context->exceptionInfo;
    if (context->rethrowTableIndex != 0)
        rethrow = 1;
    for (;;) {
        FrameState *previous = state;
        state = next_stack_level(pc, state, calleeState);
        calleeState = previous;
        if (!state)
            break;
        if (state->exceptionTable == 0)
            newModel = 0;
        else
            newModel = *state->exceptionTable == NEW_EXCEPTION_MODEL;
        if (rethrow) {
            rethrow = 0;
            handler = find_exception_handler(context->rethrowTableIndex, state->exceptionTable, exceptionInfo, 1, &cleanup);
            context->rethrowTableIndex = 0;
        } else if (newModel) {
            handler = find_exception_handler(pc, state->exceptionTable, exceptionInfo, 0, &cleanup);
        } else {
            handler = old_find_exception_handler(pc, state->exceptionTable);
        }
        if (handler) {
            if (cleanup) {
                if (!cleanupSaved) {
                    cleanupState = *state;
                    cleanupHandler = handler;
                    cleanupPc = pc;
                    cleanupSaved = 1;
                    onlyCleanup = 1;
                }
            } else {
                onlyCleanup = 0;
                break;
            }
        }
        pc = ReturnAddress(state, calleeState) - 1;
    }
    if (cleanupSaved) {
        state = &cleanupState;
        handler = cleanupHandler;
        pc = cleanupPc;
        if (onlyCleanup)
            __unwinding_cleanup();
    }
    if (!handler)
        __terminate();
    context->handler = handler;
    if (pc == throwPc) {
        state = throwerState;
    } else {
        int handlerPc = pc;
        int index;
        pc = throwPc;
        *state = *throwerState;
        while (pc != handlerPc) {
            FrameState *previous = state;
            state = next_stack_level(pc, state, calleeState);
            calleeState = previous;
            for (index = 0; index < FRAME_REGISTER_COUNT; index++)
                if (index != state->returnAddressColumn && state->saved[index])
                    copy_reg(index, state, throwerState);
            pc = ReturnAddress(state, calleeState) - 1;
        }
        if (state->saved[state->returnAddressColumn] == REGISTER_IN_REGISTER) {
            index = (int)state->registerOrOffset[state->returnAddressColumn];
            if (RegisterInWindow(index, state))
                copy_reg(index, state, throwerState);
        }
    }
    *pstate = state;
    return handler;
}
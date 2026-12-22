// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct UnalignedHalf_23FA40 { unsigned short value __attribute__((packed)); };
struct UnalignedWord_23FA40 { int value __attribute__((packed)); };

/* What a CIE says about its code: the factors its advances and offsets are scaled by. */
struct Context_23FA40 { char *augmentation; void *pointer; int codeAlignment; int dataAlignment; };

/* Where each register of the caller is saved at one address of a function. */
struct FrameState_23FA40 {
    void *cfa;
    s64 cfaOffset;
    s64 argumentsSize;
    s64 registers[80]; /* an offset from the CFA, or the register that holds the value */
    unsigned short cfaRegister;
    unsigned short returnRegister;
    char saved[80]; /* 0 not saved, 1 at an offset, 2 in a register */
};

/* The state while a table is executed: what the caller of the unwinder sees, and the states remembered below it. */
struct FrameStateStack_23FA40 {
    FrameState_23FA40 state;
    FrameStateStack_23FA40 *remembered;
};
unsigned char *func_0023F240(unsigned char *, int *);
void func_00240328(void);
void *malloc(unsigned int);
void free(void *);

/* Executes one call-frame instruction at `code` on `state`; returns the next instruction. */
unsigned char *func_0023FA40(unsigned char *code, FrameStateStack_23FA40 *stack, Context_23FA40 *context, unsigned int *address)
{
    int offset;
    int number;
    int source;
    FrameState_23FA40 *state = &stack->state;
    unsigned int opcode = *code++;

    if (opcode & 0x40) {
        *address += (opcode & 0x3F) * context->codeAlignment;
    } else if (opcode & 0x80) {
        number = opcode & 0x3F;
        code = func_0023F240(code, &offset);
        offset *= context->dataAlignment;
        state->saved[number] = 1;
        state->registers[number] = offset;
    } else if (opcode & 0xC0) {
        number = opcode & 0x3F;
        state->saved[number] = 0;
    } else {
        switch (opcode) {
        case 1:
            *address = ((UnalignedWord_23FA40 *)code)->value;
            code += 4;
            break;
        case 2:
            *address += *code++;
            break;
        case 3: {
            *address += ((UnalignedHalf_23FA40 *)code)->value;
            code += 2;
            break;
        }
        case 4:
            *address += ((UnalignedWord_23FA40 *)code)->value;
            code += 4;
            break;
        case 5:
            code = func_0023F240(code, &number);
            code = func_0023F240(code, &offset);
            offset *= context->dataAlignment;
            state->saved[number] = 1;
            state->registers[number] = offset;
            break;
        case 6:
            code = func_0023F240(code, &number);
            state->saved[number] = 0;
            break;
        case 0:
        case 7:
        case 8:
            break;
        case 9:
            code = func_0023F240(code, &number);
            code = func_0023F240(code, &source);
            state->saved[number] = 2;
            state->registers[number] = (unsigned int)source;
            break;
        case 12:
            code = func_0023F240(code, &number);
            code = func_0023F240(code, &offset);
            state->cfaRegister = number;
            state->cfaOffset = offset;
            break;
        case 13:
            code = func_0023F240(code, &number);
            state->cfaRegister = number;
            break;
        case 14:
            code = func_0023F240(code, &offset);
            state->cfaOffset = offset;
            break;
        case 10: {
            FrameStateStack_23FA40 *copy = (FrameStateStack_23FA40 *)malloc(sizeof(FrameStateStack_23FA40));
            *copy = *stack;
            stack->remembered = copy;
            break;
        }
        case 11: {
            FrameStateStack_23FA40 *copy = stack->remembered;
            *stack = *copy;
            free(copy);
            break;
        }
        case 45:
            for (number = 16; (unsigned int)number < 32; number++) {
                state->saved[number] = 1;
                state->registers[number] = (unsigned int)((number - 16) * 4);
            }
            break;
        case 46:
            code = func_0023F240(code, &offset);
            state->argumentsSize = offset;
            break;
        default:
            func_00240328();
            break;
        }
    }
    return code;
}
}

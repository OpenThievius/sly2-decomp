// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ehframe.h"
extern "C" {
struct ParseState {
    char *cursor;
    int field4;
    unsigned char unknown_0x8[8];
    unsigned short field10;
    unsigned char unknown_0x12[0xE];
};
struct ParseResult {
    unsigned char unknown_0x0[4];
    int field4;
    unsigned char unknown_0x8[0x292];
    unsigned short field29A;
    unsigned char unknown_0x29C[0x54];
} __attribute__((aligned(8)));
struct ParseWorkspace {
    ParseResult head;
    s64 trailer;
};
EHFDE *find_fde(unsigned);
uptr extract_cie_info(EHFDE *, ParseState *);
uptr execute_cfa_insn(uptr, ParseResult *, ParseState *, unsigned *);
int read_uleb128(uptr, int *);
void *memset(void *, int, unsigned);

ParseResult *func_0023FE78(unsigned limit, ParseResult *output)
{
    int skipped;
    ParseState state;
    ParseWorkspace workspace;
    EHFDE *chunk = find_fde(limit);
    if (chunk == 0)
        return 0;
    uptr cursor = extract_cie_info(chunk, &state);
    if (cursor == 0)
        return 0;
    memset(&workspace, 0, sizeof(ParseWorkspace));
    workspace.head.field29A = state.field10;
    EHCIE *header = (EHCIE *)((char *)chunk - (chunk->cieOffset - 4));
    uptr end = (uptr)((char *)header + header->length + 4);
    workspace.head.field4 = state.field4;
    if (cursor < end) {
        do {
            cursor = execute_cfa_insn(cursor, &workspace.head, &state, 0);
        } while (cursor < end);
    }
    cursor = (uptr)(chunk + 1);
    if (*state.cursor == 0x7A)
        cursor = read_uleb128(cursor, &skipped) + skipped;
    end = (uptr)((char *)chunk + chunk->length + 4);
    unsigned deadline = chunk->pcBegin;
    if (cursor < end) {
        if (limit >= deadline) {
            do {
                cursor = execute_cfa_insn(cursor, &workspace.head, &state, &deadline);
            } while (cursor < end && limit >= deadline);
        }
    }
    *output = workspace.head;
    return output;
}
}

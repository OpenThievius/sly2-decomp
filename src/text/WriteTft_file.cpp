// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X21E718-0X21EFD0: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The formatter behind the printf family, its entry points and the string functions.
#ifndef __mips__
#include <stdarg.h> /* host: the printf family passes its arguments on as a va_list and WriteTft reads them with va_arg; retail walks 8-byte slots from __builtin_next_arg */
#endif
#include "splicesizes.h"
#include "sly2.h"
#include "types.h"
#include "tft.h"
#include "include_asm.h"
#include "ctypeflags.h"

#define ARGUMENT_SLOT_SIZE 8 // retail's va_list steps over 8-byte argument slots
#define POINTER_DIGITS 8
#define CASE_OFFSET ('a' - 'A')
#define DESTROY_KEEP 2 // the destructor's flag for an object on the stack: bit 0 (free) is clear

// TFT::cbArg, the size of an integer argument.
enum FormatLength {
    FORMAT_LENGTH_INT,
    FORMAT_LENGTH_SHORT, // h
    FORMAT_LENGTH_LONG   // l, ll, L, q: 64 bits
};

// The output stream the text is written to.
struct OSTRM {
    u8 unknown_0x0[0x10];
    s32 bytesWritten;  // 0x10
    int CbWrite(void *bytes, int byteCount);
};


extern "C" void WriteTftDouble__FP3TFTP5OSTRMd_21E718(TFT *format, OSTRM *stream, double value);

extern "C" void WriteTftPchz__FP3TFTP5OSTRMPc_21E718(TFT *format, OSTRM *stream, char *text);

extern "C" void WriteTftUl__FP3TFTP5OSTRMUl_21E718(TFT *format, OSTRM *stream, u64 value);

extern "C" int strlen_21E718(const char *);

// What goes around a vector's or matrix's rows and elements.
extern "C" char RO_002A9500[]; // "\n"
extern "C" char RO_002A9508[]; // ",\n"
extern "C" char RO_002A9510[]; // "{ "
extern "C" char RO_002A9518[]; // ", "
extern "C" char RO_002A9520[]; // " }"

// Writes one parsed conversion, taking its argument from the caller's list; an unknown one is written as it stands.
#ifdef __mips__
void WriteTft__FP3TFTP5OSTRMPPcPci(TFT *format, OSTRM *stream, char **arguments, char *specification, int specificationLength)
#else
void WriteTft__FP3TFTP5OSTRMPPcPci(TFT *format, OSTRM *stream, va_list *arguments, char *specification, int specificationLength) /* host: advances the caller's va_list */
#endif
{
    u64 value;
    switch (format->chType) {
    case '%':
        stream->CbWrite(&format->chType, 1);
        return;
    case 'c': {
        signed char characters[16];
#ifdef __mips__
        char *slot = *arguments;
        *arguments = slot + ARGUMENT_SLOT_SIZE;
        int ch = *(unsigned char *)slot;
#else
        int ch = (unsigned char)va_arg(*arguments, int); /* host: a char argument arrives promoted to int; retail reads the slot's low byte */
#endif
        characters[0] = ch;
        stream->CbWrite(characters, 1);
        return;
    }
    case 's': {
#ifdef __mips__
        char *slot = *arguments;
        *arguments = slot + ARGUMENT_SLOT_SIZE;
        WriteTftPchz__FP3TFTP5OSTRMPc_21E718(format, stream, *(char **)slot);
#else
        WriteTftPchz__FP3TFTP5OSTRMPc_21E718(format, stream, va_arg(*arguments, char *));
#endif
        return;
    }
    case 'p':
        format->cchPrec = POINTER_DIGITS;
        format->chType = 'x';
        format->cbArg = FORMAT_LENGTH_INT;
#ifndef __mips__
        /* host: a pointer is wider than retail's 32-bit slot read (cbArg 0), so %p reads a void * */
        WriteTftUl__FP3TFTP5OSTRMUl_21E718(format, stream, (u64)va_arg(*arguments, void *));
        return;
#endif
    case 'b': case 'd': case 'i': case 'o': case 'u': case 'x':
        switch (format->cbArg) {
#ifdef __mips__
        case FORMAT_LENGTH_INT: case FORMAT_LENGTH_SHORT: { char *slot = *arguments; *arguments = slot + ARGUMENT_SLOT_SIZE; value = *(unsigned *)slot; break; }
        case FORMAT_LENGTH_LONG: { char *slot = *arguments; *arguments = slot + ARGUMENT_SLOT_SIZE; value = *(u64 *)slot; break; }
#else
        case FORMAT_LENGTH_INT: case FORMAT_LENGTH_SHORT: value = va_arg(*arguments, unsigned); break; /* host: an int, or a short promoted to int, read as retail reads the slot */
        case FORMAT_LENGTH_LONG: value = va_arg(*arguments, u64); break; /* host: a 64-bit argument (`l`, `ll`, `L`, `q`) */
#endif
        }
        WriteTftUl__FP3TFTP5OSTRMUl_21E718(format, stream, value);
        return;
    case 'e': case 'f': case 'g':
        if (format->cVecElem != 0) {
            const char *matrixBreak = RO_002A9500;
#ifdef __mips__
            char *slot = *arguments;
#endif
            const char *rowSeparator = RO_002A9508;
            const char *rowOpen = RO_002A9510;
#ifdef __mips__
            *arguments = slot + ARGUMENT_SLOT_SIZE;
#endif
            const char *elementSeparator = RO_002A9518;
            const char *rowClose = RO_002A9520;
#ifdef __mips__
            float *element = *(float **)slot;
#else
            float *element = va_arg(*arguments, float *); /* host: a vector or matrix conversion takes a pointer to its floats */
#endif
            if (format->cVecRow >= 2) {
                stream->CbWrite((void *)matrixBreak, strlen_21E718(matrixBreak));
            }
            for (int row = 0; row < format->cVecRow; ) {
                int nextRow;
                if (row != 0)
                    stream->CbWrite((void *)rowSeparator, strlen_21E718(rowSeparator));
                nextRow = row + 1;
                stream->CbWrite((void *)rowOpen, strlen_21E718(rowOpen));
                for (int column = 0; column < format->cVecElem; column++) {
                    if (column != 0)
                        stream->CbWrite((void *)elementSeparator, strlen_21E718(elementSeparator));
                    WriteTftDouble__FP3TFTP5OSTRMd_21E718(format, stream, (double)*element++);
                }
                stream->CbWrite((void *)rowClose, strlen_21E718(rowClose));
                row = nextRow;
            }
            if (format->cVecRow >= 2) {
                stream->CbWrite((void *)matrixBreak, strlen_21E718(matrixBreak));
            }
        } else {
#ifdef __mips__
            char *slot = *arguments;
            *arguments = slot + ARGUMENT_SLOT_SIZE;
            WriteTftDouble__FP3TFTP5OSTRMd_21E718(format, stream, *(double *)slot);
#else
            WriteTftDouble__FP3TFTP5OSTRMd_21E718(format, stream, va_arg(*arguments, double));
#endif
        }
        return;
    case 'n':
        switch (format->cbArg) {
#ifdef __mips__
        case FORMAT_LENGTH_INT: { char *slot = *arguments; *arguments = slot + ARGUMENT_SLOT_SIZE; **(int **)slot = stream->bytesWritten; break; }
        case FORMAT_LENGTH_SHORT: { char *slot = *arguments; *arguments = slot + ARGUMENT_SLOT_SIZE; short *target = *(short **)slot; int n = stream->bytesWritten; *target = n; break; }
        case FORMAT_LENGTH_LONG: { char *slot = *arguments; *arguments = slot + ARGUMENT_SLOT_SIZE; **(s64 **)slot = stream->bytesWritten; break; }
#else
        case FORMAT_LENGTH_INT: *va_arg(*arguments, int *) = stream->bytesWritten; break;
        case FORMAT_LENGTH_SHORT: *va_arg(*arguments, short *) = stream->bytesWritten; break;
        case FORMAT_LENGTH_LONG: *va_arg(*arguments, s64 *) = stream->bytesWritten; break;
#endif
        }
        return;
    default:
        stream->CbWrite(specification, specificationLength);
        return;
    }
}

extern "C" char *strchr_21EAC8(const char *, int);

extern "C" unsigned strlen_21EAC8(const char *);

#ifdef __mips__
int CchParsePchzTft(char *, TFT *, char **);
#else
int CchParsePchzTft(char *, TFT *, va_list *);
#endif

// Writes the format to the stream: the text between the conversions as it is, each conversion through WriteTft.
#ifdef __mips__
int CchOstrmPrintf(OSTRM *stream, char *format, char *va)
#else
int CchOstrmPrintf(OSTRM *stream, char *format, va_list va) /* host: the parser and WriteTft advance a copy, as retail advances its local cursor */
#endif
{
    TFT conversion;
#ifdef __mips__
    char *arguments = va;
#else
    va_list arguments;
    va_copy(arguments, va);
#endif
    if (*(unsigned char *)format != 0) {
        do {
            char *percent = strchr_21EAC8(format, '%');
            int literal = (int)(percent - format);
            if (percent == 0) {
                literal = strlen_21EAC8(format);
                percent = format + literal;
            }
            if (literal != 0) {
                int  written;
                written = stream->CbWrite(format, literal);
                if (written < literal)
                    break;
                format = percent;
            }
            if (*(unsigned char *)format == '%') {
                int specificationLength = CchParsePchzTft(format, &conversion, &arguments);
                WriteTft__FP3TFTP5OSTRMPPcPci(&conversion, stream, &arguments, format, specificationLength);
                format += specificationLength;
            }
        } while (*(unsigned char *)format != 0);
    }
#ifndef __mips__
    va_end(arguments);
#endif
    return stream->bytesWritten;
}

// The stream with its text buffer, as large as the frame keeps it.
struct OSTRM_21EBB8 {
    char bytes[0x420];
};

#ifdef __mips__
extern "C" s32 CchOstrmPrintf__FP5OSTRMPcT1_21EBB8(OSTRM_21EBB8 *, char *, void *);
#else
extern "C" s32 CchOstrmPrintf__FP5OSTRMPcT1_21EBB8(OSTRM_21EBB8 *, char *, va_list);
#endif

extern "C" void c21EBB8__5OSTRMi(OSTRM_21EBB8 *, s32);

extern "C" void func_0020D618(OSTRM_21EBB8 *, s32);

#ifdef __mips__
extern "C" s32 vprintf(char *format, void *arguments) {
#else
extern "C" s32 vprintf(char *format, va_list arguments) { /* host: printf's va_list, passed on to CchOstrmPrintf */
#endif
    OSTRM_21EBB8 stream __attribute__((aligned(16)));
    s32 length;

    c21EBB8__5OSTRMi(&stream, -1);
    length = CchOstrmPrintf__FP5OSTRMPcT1_21EBB8(&stream, format, arguments);
    func_0020D618(&stream, DESTROY_KEEP);
    return length;
}

#ifdef __mips__
typedef char *va_list;
#endif

extern "C" int vprintf_21EC18(const char *, va_list);

extern "C" int printf(const char *format, ...) {
#ifdef __mips__
    va_list args = (va_list)__builtin_next_arg(format) - 56;
    return vprintf_21EC18(format, args);
#else
    va_list args; /* host: the arguments after format, passed on through stdarg */
    va_start(args, format);
    int length = vprintf_21EC18(format, args);
    va_end(args);
    return length;
#endif
}

// The stream with its text buffer, as large as the frame keeps it.
struct OSTRM_21EC60 {
    char bytes[0x420];
};

#ifdef __mips__
extern "C" s32 CchOstrmPrintf__FP5OSTRMPcT1_21EC60(OSTRM_21EC60 *, char *, void *);
#else
extern "C" s32 CchOstrmPrintf__FP5OSTRMPcT1_21EC60(OSTRM_21EC60 *, char *, va_list);
#endif

extern "C" void c21EC60__5OSTRMPvi(OSTRM_21EC60 *, char *, s32);

extern "C" void func_0020D618_21EC60(OSTRM_21EC60 *, s32);

#ifdef __mips__
extern "C" s32 vsprintf(char *buffer, char *format, void *arguments) {
#else
extern "C" s32 vsprintf(char *buffer, char *format, va_list arguments) { /* host: sprintf's va_list, passed on to CchOstrmPrintf */
#endif
    OSTRM_21EC60 stream __attribute__((aligned(16)));
    s32 length;

    c21EC60__5OSTRMPvi(&stream, buffer, 0);
    length = CchOstrmPrintf__FP5OSTRMPcT1_21EC60(&stream, format, arguments);
    buffer[length] = 0;
    func_0020D618_21EC60(&stream, DESTROY_KEEP);
    return length;
}

extern "C" int vsprintf_21ECD8(char *, const char *, va_list);

extern "C" int sprintf(char *buffer, const char *format, ...) {
#ifdef __mips__
    va_list args = (va_list)__builtin_next_arg(format) - 48;
    return vsprintf_21ECD8(buffer, format, args);
#else
    va_list args; /* host: the arguments after format, passed on through stdarg */
    va_start(args, format);
    int length = vsprintf_21ECD8(buffer, format, args);
    va_end(args);
    return length;
#endif
}

INCLUDE_ASM(0X21ED20);

extern "C" int strlen(const unsigned char *string)
{
    int length = 0;
    while (*string) { string++; length++; }
    return length;
}

extern "C" void CopyAb__FPvT0Ui_21ED58(void *, void *, u32);

extern "C" u32 strlen_21ED58(char *);

extern "C" char *strcpy(char *destination, char *source) {
    CopyAb__FPvT0Ui_21ED58(destination, source, strlen_21ED58(source) + 1);
    return destination;
}

extern "C" void CopyAb__FPvT0Ui_21EDA0(void *, void *, u32);

extern "C" u32 strlen_21EDA0(char *);

extern "C" char *strcat(char *destination, char *source) {
    u32 lengthDestination;
    u32 length;

    lengthDestination = strlen_21EDA0(destination);
    length = strlen_21EDA0(source);
    CopyAb__FPvT0Ui_21EDA0(destination + lengthDestination, source, length + 1);
    return destination;
}

extern "C" char *strchr(const unsigned char *string, int ch)
{
    const unsigned char *cursor = string;
    do {
        if (*cursor == ch) return (char *)cursor;
    } while (*cursor++);
    return 0;
}

INCLUDE_ASM(0X21EE28);

extern "C" const unsigned char RO_002AA6A1[]; // the CTYPE_* class bits of each character

void UpperizePchz(char *string) {
    unsigned char *cursor = (unsigned char *)string;
    if (*cursor != 0) {
        do {
            unsigned char ch = *cursor;
            int upper = ch - CASE_OFFSET;
            if (!(RO_002AA6A1[ch] & CTYPE_LOWER)) upper = ch;
            *cursor = upper;
            cursor++;
        } while (*cursor != 0);
    }
}

extern "C" {
struct SLOTHEAP;

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *heap, s32 slotSize, s32 slotCount, s32 alignment);

// The node heaps every module shares, and how many modules have asked for each.
extern s32 B_002DD2E0; // pairs
extern s32 B_002DD2E4; // varbs
extern s32 B_002DD2E8; // frames
extern s32 B_002DD2EC; // procedures
extern s32 B_002DD2F0; // sidebags
extern s32 B_002DD2F4; // methods

extern struct SLOTHEAP B_004520A8;
extern struct SLOTHEAP B_004520D0;
extern struct SLOTHEAP B_004520F8;
extern struct SLOTHEAP B_00452120;
extern struct SLOTHEAP B_00452148;
extern struct SLOTHEAP B_00452170;

#define DEFAULT_INIT_PRIORITY 0xFFFF
#define NODE_HEAP_ALIGNMENT 0x10

// The module's static initializer: the first module to run creates the shared node heaps.
void func_0021EE78(s32 initialize, s32 priority) {
    if ((priority == DEFAULT_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, NODE_HEAP_ALIGNMENT);
        }
    }
}
}

extern "C" {
void func_0021EE78_21EFB0(s32 initialize, s32 priority);

void InitSharedSlotheaps_thunk(void) {
    func_0021EE78_21EFB0(1, DEFAULT_INIT_PRIORITY);
}
}

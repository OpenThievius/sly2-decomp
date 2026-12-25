// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef __mips__
#include <stdarg.h> /* host: a `*` width or precision comes from the caller's va_list; retail steps a pointer over 8-byte argument slots */
#endif
#include "sly2.h"
#include "tft.h"
#include "ctypeflags.h"
extern unsigned char RO_002AA6A1[]; // the CTYPE_* class bits of each character

#define TFT_CLEARED_BYTES 0x34
#define CASE_OFFSET ('a' - 'A')

// The steps of the parser, in the order a conversion is written.
enum FormatParseState {
    FORMAT_PARSE_PERCENT,    // the '%'
    FORMAT_PARSE_FLAGS,      // - + space # 0
    FORMAT_PARSE_WIDTH,      // the width and an optional '.'
    FORMAT_PARSE_PRECISION,  // the precision after the '.'
    FORMAT_PARSE_LENGTH,     // h, l, ll, L, q, or a vector's v, V, m, M
    FORMAT_PARSE_CONVERSION, // the conversion letter
    FORMAT_PARSE_DONE
};

// TFT::cbArg, the size of an integer argument.
enum FormatLength {
    FORMAT_LENGTH_INT,
    FORMAT_LENGTH_SHORT, // h
    FORMAT_LENGTH_LONG   // l, ll, L, q: 64 bits
};

int CchParsePchzInt(char *, int *);

// Fills the record from the conversion at the text (a '*' takes the next argument) and gives the count of characters read.
#ifdef __mips__
int CchParsePchzTft(char *text, TFT *format, char **arguments)
#else
int CchParsePchzTft(char *text, TFT *format, va_list *arguments) /* host: advances the caller's va_list, as retail advances its slot pointer */
#endif
{
    int state = FORMAT_PARSE_PERCENT;
    unsigned char *cursor = (unsigned char *)text;
    int next;

    memset(format, 0, TFT_CLEARED_BYTES);
    if (*cursor != 0) {
        for (;;) {
            int advance = 0;
            next = state;
            switch (state) {
            case FORMAT_PARSE_PERCENT: {
                int ch = *cursor;
                if (ch != '%') {
                    next = FORMAT_PARSE_DONE;
                } else {
                    int following = cursor[1];
                    next = FORMAT_PARSE_FLAGS;
                    if (following == ch) {
                        format->chType = following;
                        next = FORMAT_PARSE_DONE;
                        advance = 2;
                    } else {
                        advance = 1;
                    }
                }
                break;
            }
            case FORMAT_PARSE_FLAGS:
                switch (*cursor) {
                case '-':
                    format->fLeft = 1;
                    advance = 1;
                    break;
                case '+':
                    format->fPlus = 1;
                    advance = 1;
                    break;
                case ' ':
                    format->fSpace = 1;
                    advance = 1;
                    break;
                case '#':
                    format->fAlt = 1;
                    advance = 1;
                    break;
                case '0':
                    format->fZero = 1;
                    advance = 1;
                    break;
                default:
                    next = FORMAT_PARSE_WIDTH;
                    break;
                }
                break;
            case FORMAT_PARSE_WIDTH:
                if (*cursor == '*') {
#ifdef __mips__
                    int *argument = (int *)*arguments;
                    int width;
                    *arguments = (char *)(argument + 2);
                    width = *argument;
#else
                    int width = va_arg(*arguments, int);
#endif
                    format->cchWidth = width;
                    if (width < 0) {
                        width = (width < 0) ? -width : width;
                        format->fLeft = 1;
                        format->cchWidth = width;
                    }
                    advance = 1;
                } else {
                    advance = CchParsePchzInt((char *)cursor, &format->cchWidth);
                }
                if (cursor[advance] == '.') {
                    next = FORMAT_PARSE_PRECISION;
                    advance++;
                } else {
                    next = FORMAT_PARSE_LENGTH;
                }
                break;
            case FORMAT_PARSE_PRECISION:
                if (*cursor == '*') {
#ifdef __mips__
                    int *argument = (int *)*arguments;
                    int precision;
                    *arguments = (char *)(argument + 2);
                    precision = *argument;
#else
                    int precision = va_arg(*arguments, int);
#endif
                    advance = 1;
                    precision = (precision < 0) ? -precision : precision;
                    format->cchPrec = precision;
                } else {
                    advance = CchParsePchzInt((char *)cursor, &format->cchPrec);
                }
                format->fPrec = format->cchPrec == 0;
                next = FORMAT_PARSE_LENGTH;
                break;
            case FORMAT_PARSE_LENGTH: {
                switch (*cursor) {
                case 'h':
                    format->cbArg = FORMAT_LENGTH_SHORT;
                    advance = 1;
                    break;
                case 'l':
                    advance = 1;
                    if (cursor[1] != 'l') {
                        format->cbArg = FORMAT_LENGTH_LONG;
                        break;
                    }
                case 'L':
                case 'q':
                    format->cbArg = FORMAT_LENGTH_LONG;
                    advance++;
                    break;
                case 'M':
                case 'V':
                case 'm':
                case 'v': {
                    int elementCount = 3;
                    int rowCount = 1;
                    int ch;
                    int lower;
                    if (RO_002AA6A1[*cursor] & CTYPE_UPPER)
                        elementCount = 4;
                    format->cVecElem = elementCount;
                    ch = *cursor;
                    lower = (RO_002AA6A1[ch] & CTYPE_UPPER) ? ch + CASE_OFFSET : ch;
                    if (lower ^ 'v')
                        rowCount = elementCount;
                    format->cVecRow = rowCount;
                    advance = 1;
                    break;
                }
                default:
                    break;
                }
                next = FORMAT_PARSE_CONVERSION;
                break;
            }
            case FORMAT_PARSE_CONVERSION:
                if (*cursor != '%') {
                    int ch = *cursor;
                    int letter;
                    int lower;
                    format->fUpper = RO_002AA6A1[ch] & CTYPE_UPPER;
                    letter = *cursor;
                    lower = (RO_002AA6A1[letter] & CTYPE_UPPER) ? letter + CASE_OFFSET : letter;
                    format->chType = lower;
                }
                advance = 1;
                next = FORMAT_PARSE_DONE;
                break;
            default:
                return (int)(cursor - (unsigned char *)text);
            }
            cursor += advance;
            state = next;
            if (*cursor == 0 || next == FORMAT_PARSE_DONE)
                break;
        }
    }
    return (int)(cursor - (unsigned char *)text);
}

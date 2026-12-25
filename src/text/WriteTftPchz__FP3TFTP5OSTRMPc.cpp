#include "tft.h"
struct OSTRM { int CbWrite(void *bytes, int byteCount); };
extern "C" unsigned int strlen(const char *);
extern "C" const char RO_STR_002A9370[]; // "(null)"

static inline void WriteRepeat(OSTRM *stream, char ch, int count)
{
    unsigned char buffer[16];
    buffer[0] = ch;
    while (count-- > 0) {
        if (stream->CbWrite(buffer, 1) != 1)
            break;
    }
}

// Writes a string conversion, cut to the precision and padded to the width.
void WriteTftPchz(TFT *format, OSTRM *stream, char *text)
{
    if (text == 0)
        text = (char *)RO_STR_002A9370;

    int padRight = 0;
    int length = strlen(text);
    int written = length;
    int padLeft = 0;
    if (format->cchPrec != 0 && format->cchPrec < length) {
        written = format->cchPrec;
    } else {
        if (format->fPrec != 0)
            written = 0;
    }

    char pad;
    if (written < format->cchWidth) {
        pad = format->fZero != 0 ? '0' : ' ';
        int total = format->cchWidth - written;
        if (format->fLeft != 0)
            padRight = total;
        else
            padLeft = total;
    }
    WriteRepeat(stream, pad, padLeft);
    stream->CbWrite(text, written);
    WriteRepeat(stream, ' ', padRight);
}

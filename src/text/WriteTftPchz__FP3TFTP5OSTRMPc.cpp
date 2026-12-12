#include "tft.h"
struct OSTRM { int CbWrite(void *pv, int cb); };
extern "C" unsigned int strlen(const char *);
extern "C" const char RO_STR_002A9370[];

static inline void WriteRepeat(OSTRM *postrm, char ch, int count)
{
    unsigned char buffer[16];
    buffer[0] = ch;
    while (count-- > 0) {
        if (postrm->CbWrite(buffer, 1) != 1)
            break;
    }
}

void WriteTftPchz(TFT *ptft, OSTRM *postrm, char *pchz)
{
    if (pchz == 0)
        pchz = (char *)RO_STR_002A9370;

    int padRight = 0;
    int length = strlen(pchz);
    int written = length;
    int padLeft = 0;
    if (ptft->cchPrec != 0 && ptft->cchPrec < length) {
        written = ptft->cchPrec;
    } else {
        if (ptft->fPrec != 0)
            written = 0;
    }

    char pad;
    if (written < ptft->cchWidth) {
        pad = ptft->fZero != 0 ? '0' : ' ';
        int total = ptft->cchWidth - written;
        if (ptft->fLeft != 0)
            padRight = total;
        else
            padLeft = total;
    }
    WriteRepeat(postrm, pad, padLeft);
    postrm->CbWrite(pchz, written);
    WriteRepeat(postrm, ' ', padRight);
}

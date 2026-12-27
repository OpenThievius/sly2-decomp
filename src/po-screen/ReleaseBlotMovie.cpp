#include "blot.h"
extern "C" {
void ClearSl(SL *);
void ReleaseBlotMovie(BLOT *pblot) {
    pblot->field_0xF8 = 0;
    pblot->field_0x50 = 0;
    pblot->achar = 0;
    pblot->csprite = 0;
    pblot->asprite = 0;
    ClearSl(&pblot->sl);
    BLOTSTREAM *pstream = pblot->pstream;
    pstream->start = 0;
    pstream->end = 0;
}
}

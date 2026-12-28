#include "blot.h"
extern "C" int IsBlotCovered(BLOT *);

// Whether the blot is to be drawn: it plays a label and no modal blot covers it.
extern "C" int IsBlotMovieDrawn(BLOT *blot)
{
    if (blot->cur == -1) return 0;
    return IsBlotCovered(blot) == 0;
}

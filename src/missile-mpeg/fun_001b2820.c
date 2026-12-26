#include "m2c_macros.h"
#ifdef VERSION_EU
#include "cmpeg.h"
#include "lm.h"

/* the subtitle of a movie: the text to show and when, in seconds from the last picture (DrawMpegFrame, MpegDisplayThread) */
struct SUBTITLE {
    struct MOVIE *pmovie;
    s32 stringId;
    struct LM lm;
};
#define SUBTITLE_COUNT 8

extern s32 B_002E1E54;                               /* the language in use (CMpeg_Start's audio track - 1) */
extern struct SUBTITLE g_asubtitle[SUBTITLE_COUNT];  /* 0x2C7548 */

/* the same movie: the same record, or records with the same key (field_0x8 under field_0x38). It compares two table fields through their
   addresses: retail keeps the argument and its copy apart, which the by-value form of Execute__5CMpeg folds (score 8). */
static inline int SameMovie(struct MOVIE **ppmovieLeft, struct MOVIE **ppmovieRight)
{
    if (*ppmovieLeft == *ppmovieRight) return 1;
    if (*ppmovieLeft == 0) return 0;
    if (*ppmovieRight == 0) return 0;
    return ((*ppmovieLeft)->field_0x8 ^ (*ppmovieLeft)->field_0x38) == ((*ppmovieRight)->field_0x8 ^ (*ppmovieRight)->field_0x38);
}

/* The subtitle of a movie, or 0: language 0 shows none. */
struct SUBTITLE *func_001B2820(struct MOVIE *pmovie)
{
    u32 isubtitle;

    if (B_002E1E54 == 0)
        return 0;
    for (isubtitle = 0; isubtitle < SUBTITLE_COUNT; isubtitle++) {
        struct SUBTITLE *psubtitle = &g_asubtitle[isubtitle];
        if (SameMovie(&pmovie, &psubtitle->pmovie))
            return psubtitle;
    }
    return 0;
}
#else

s32 func_001B2820(struct MOVIE *pmovie) {
    return 0;
}
#endif

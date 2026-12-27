/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "swview.h"

#ifdef __mips__
/* The switch message key: an 8-byte struct of halfwords, passed by value in one 64-bit register. */
typedef struct SwKey {
    short kind;
    short id;
    union {
        struct {
            short sub;
            short extra;
        } part;
        int whole;
    } detail;
} SwKey;

/* Queued callback entry (QueueSwCallback fills it: fn at 0, key at 4, arg at 0xC; next link at 0x10). */
struct CB {
    int fn;
    SwKey key;
    int arg;
    struct CB *next;
};

void QueueSwCallback(struct SWVIEW *psw, int fn, SwKey key, int arg);

/*
 * The key arrives in one register and is read back by its parts (key.id and key.detail.part.sub as halfwords, key.detail.whole as
 * a word); it goes on to QueueSwCallback as the 8-byte struct it is. C, not C++: in C++ the by-value struct argument is first copied
 * to a temporary.
 */
void QueueSwCallbackOnce(struct SWVIEW *psw, int fn, SwKey key, int arg)
{
    struct CB *callback;

    for (callback = psw->pcbFirst; callback != 0; callback = callback->next) {
        if (callback->fn == fn && callback->key.id == key.id) {
            if ((callback->key.id != -1 && callback->key.detail.part.sub == key.detail.part.sub)
                    || callback->key.detail.whole == key.detail.whole) {
                if (callback->arg == arg) {
                    return;
                }
            }
        }
    }
    QueueSwCallback(psw, fn, key, arg);
}
#else
#include "swcb.h"

/* On a host the entry holds the whole PMF (swcb.h): the callback arrives as the constant's address. */
struct SW;
struct CB *PcbFirstSw(struct SW *psw);
void QueueSwCallback(struct SW *psw, void *plo, PMFARG pmf, int arg);

void QueueSwCallbackOnce(struct SW *psw, void *plo, PMFARG pmfArg, int arg)
{
    const PMF *pmf = (const PMF *)pmfArg;
    struct CB *callback;

    for (callback = PcbFirstSw(psw); callback != 0; callback = callback->pnext) {
        if (callback->plo == plo && callback->pmf.index == pmf->index) {
            if ((callback->pmf.index != -1 && callback->pmf.pfn_or_delta2.delta2 == pmf->pfn_or_delta2.delta2)
                    || callback->pmf.pfn_or_delta2.pfn == pmf->pfn_or_delta2.pfn) {
                if (callback->nArg == arg) {
                    return;
                }
            }
        }
    }
    QueueSwCallback(psw, plo, pmfArg, arg);
}
#endif

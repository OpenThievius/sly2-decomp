#include "types.h"

#include "zpr.h"

extern "C" int ICeilLog2(int);
extern "C" void FlushZprPage(ZPR *);

/* Takes count blocks from the ZPR: the first chunk of the smallest free class that fits (class ICeilLog2(count - 1) + 1 up), its start
   advancing; a chunk that is used up leaves its list, one with blocks left moves to the class of what is left; with no chunk to take, the
   cursor advances, flushing the partial page first. Near miss (21): retail keeps zpr in $s3 and the list head in $s2, this swaps them. */
extern "C" int AllocZpr(ZPR *zpr, int count)
{
    int alloc;
    unsigned iclass = ICeilLog2(count - 1) + 1;
    int mask = -0x80;
    goto test;
loop:
    {
        CHUNK **afree = zpr->free;
        CHUNK **head = &afree[iclass];
        CHUNK *chunk = *head;
        if (chunk != 0) {
            alloc = chunk->start;
            chunk->start = alloc + count;
            if (chunk->start == chunk->end) {
                *head = chunk->next;
            } else {
                int rest = ICeilLog2(chunk->end - chunk->start);
                CHUNK **prest = &afree[rest];
                if (rest != iclass) {
                    *head = chunk->next;
                    chunk->next = *prest;
                    *prest = chunk;
                }
            }
            goto done;
        }
    }
    iclass++;
test:
    if (iclass < 8)
        goto loop;
    if (((zpr->cur + count) & mask) != (zpr->cur & mask))
        FlushZprPage(zpr);
    alloc = zpr->cur;
    zpr->cur = alloc + count;
done:
    return alloc;
}

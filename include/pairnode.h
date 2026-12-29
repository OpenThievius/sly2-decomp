/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PAIRNODE, a 0x14-byte node of the garbage collector's pair pool (chunks of 0x2000 of them, g_apchunkPair): PpairNew sets words 0x8
   (-1) and 0x10 (0); LinkPairNode packs the chunk and node indexes of its list neighbours into grf. Readers: PpairNew, LinkPairNode.
   It is CPair's slot (timedcall.h): 0x8 is its CRef's tag kind (TAGK_Nil is -1), 0xC that CRef's payload and 0x10 the next pair, so
   the payload and the link are typed as CPair's are and the node is CPair's size on any build: LinkPairNode's `pchunk + index` and
   `pnode - pchunk` step by the pair heap's slot (PAIR_SIZE, splicesizes.h) on a host too. C and C++. */
#ifndef SLY2_PAIRNODE_H
#define SLY2_PAIRNODE_H
#include "cref.h"
struct PAIRNODE {
    unsigned char unknown_0x0[4];
    int grf;
    int field_0x8;               /* CPair::ref.m_tagk */
    union TAG tag;               /* CPair::ref.m_tag */
    struct PAIRNODE *field_0x10; /* CPair::next */
};

#if defined(__mips__)
typedef char check_PAIRNODE_size[(sizeof(struct PAIRNODE) == 0x14) ? 1 : -1];
#else
#include "timedcall.h"
typedef char check_PAIRNODE_size[(sizeof(struct PAIRNODE) == sizeof(struct CPair)) ? 1 : -1];
#endif
#endif

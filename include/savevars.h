/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The save variables: the records that say where each named value lies in the save data, and the path that names one. FFindSaveVar walks
   the records along a path, RefGetSaveValue and RefSetSaveValue read and write the value it finds. The world keeps them at 0x3A18 (sw.h).
   InitSymtab, AddSymtabEntry and SymidFindSymtab work on the symbol table. C and C++. */
#ifndef SLY2_SAVEVARS_H
#define SLY2_SAVEVARS_H
#include "types.h"

/* a path to a value: the count of symbol ids and the ids, outermost first (PpathClueFlag, PpathVaultFlag and ConvertListToSavePath build one) */
struct SAVEPATH {
    /* 0x0 */ s32 csym;
    /* 0x4 */ u16 *asymid;
};

/* SAVEVARREC::savek */
enum SAVEK {
    SAVEK_Group = -1, /* a group of records, no value */
    SAVEK_Int0 = 0,   /* 0, 1, 2, 9 and 10 are read and written as a word */
    SAVEK_Int1 = 1,
    SAVEK_Int2 = 2,
    SAVEK_Float = 3,
    SAVEK_Bool = 4,   /* one word, or one bit per element */
    SAVEK_Vector = 5,
    SAVEK_Clq = 6,
    SAVEK_Lm = 7,
    SAVEK_Smp = 8,
    SAVEK_Int9 = 9,
    SAVEK_Int10 = 10
};

/* one record (0xA bytes): a name, the kind of its value and where that lies */
struct SAVEVARREC {
    /* 0x0 */ s16 symid;
    /* 0x2 */ s8 savek;       /* the kind of value, RefGetSaveValue's switch; -1: a group of records, no value */
    /* 0x3 */ u8 cElement;    /* the number of values, 0 for a single one */
    /* 0x4 */ u16 ib;         /* the value's offset in the save data */
    /* 0x6 */ u16 irecChild;
    /* 0x8 */ u16 irecNext;
};

/* a name of the symbol table */
struct SYMENTRY {
    /* 0x0 */ u32 nHash;
    /* 0x4 */ const char *pchz;
    /* 0x8 */ s32 symid;
    /* 0xC */ struct SYMENTRY *next; /* the next entry of the bucket */
};

/* the names, in 53 hash buckets */
struct SYMTAB {
    /* 0x00 */ struct SYMENTRY *bucket[53];
    /* 0xD4 */ s32 cfree;               /* the entries not used yet */
    /* 0xD8 */ struct SYMENTRY *ents;   /* the array InitSymtab allocates */
};

/* the table of records and the names they go by */
struct SAVEVARS {
    /* 0x0 */ s32 crec;
    /* 0x4 */ struct SAVEVARREC *arec;
    /* 0x8 */ struct SYMTAB symtab;
};

/* what FFindSaveVar finds: a record and the index of the value in it */
struct SAVEVARLOC {
    /* 0x0 */ struct SAVEVARREC *prec;
    /* 0x4 */ s32 iElement;
};

#if defined(__mips__)
typedef char check_SAVEPATH_size[(sizeof(struct SAVEPATH) == 0x8) ? 1 : -1];
typedef char check_SAVEVARREC_size[(sizeof(struct SAVEVARREC) == 0xA) ? 1 : -1];
typedef char check_SAVEVARS_size[(sizeof(struct SAVEVARS) == 0xE4) ? 1 : -1];
typedef char check_SAVEVARLOC_size[(sizeof(struct SAVEVARLOC) == 0x8) ? 1 : -1];
#endif

/* the sum of the bytes, which the save data keeps of the variables' records to tell their layout */
static __inline__ int NChecksum(const u8 *pb, int cb)
{
    int sum = 0;
    for (; cb != 0; cb--)
        sum += *pb++;
    return sum;
}

static __inline__ int NChecksumSaveVars(struct SAVEVARS *psavevars)
{
    return NChecksum((const u8 *)psavevars->arec, psavevars->crec * sizeof(struct SAVEVARREC));
}

#ifdef __cplusplus
/* Functions that several sources call. */
struct CRFODB;
struct SAVEDATA;

extern "C" {
int FFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, SAVEVARLOC *psavevarloc);
SAVEPATH *PpathClueFlag(int idClue);
SAVEPATH *PpathCrfodbLoot(CRFODB *guard);
SAVEPATH *PpathFindBootyOid(int oid);
SAVEPATH *PpathVaultFlag();
SAVEPATH *PsavepathNew(const char *first, ...);
void SnapshotSaveData(SAVEVARS *vars, SAVEDATA *data);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
SAVEPATH *PpathConcatStack(SAVEPATH *a, SAVEPATH *b);
}
#endif

#endif

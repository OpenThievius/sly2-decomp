/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The exception-handling frame tables' two record kinds, as the unwinder's lookup (func_0023FE78) and its record decoder
   (extract_cie_info) read them. A record opens with its length (the bytes after the word). An EHFDE (a frame description entry) holds
   the distance back to its EHCIE (the common information it shares: extract_cie_info reads its augmentation string), the first address it
   covers and the size of the range; its instructions start at 0x10. Names and layout from what the code does (the DWARF
   frame-table format is public). Readers: extract_cie_info (length of the CIE is not read there), func_0023FE78. */
#ifndef SLY2_EHFRAME_H
#define SLY2_EHFRAME_H
struct EHCIE {
    int length;
};
struct EHFDE {
    int length;
    int cieOffset;           /* the distance from this word back to the CIE's 0x4 */
    unsigned pcBegin;        /* func_0023FE78 compares its limit with it */
    unsigned char unknown_0xC[4]; /* the size of the range it covers */
};

/* One registered table of frame entries (RegisterGlobalObject links it into the list at 0x450278): the address range it covers and its
   entries sorted by address. frame_init fills it on first use, find_fde looks an address up. */
struct EHREGION {
    /* 0x00 */ unsigned low;
    /* 0x04 */ unsigned high;
    /* 0x08 */ void *source;            /* the one table, when entries is 0 */
    /* 0x0C */ struct EHFDE **entries;  /* before the first use: a list of tables that ends with 0 */
    /* 0x10 */ unsigned count;
    /* 0x14 */ struct EHREGION *next;
};
#endif

// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2BCD00-0X2BD260: the gadget table, 0x2B rows of GADGETDEF (include/shopmenu.h, 0x20 bytes). Splat cut it at 0X2BCD04
// (piece data/game-stepguard) because ShopMenu_UpdateBlot reads the `type` column through %hi/%lo(D_002BCD04); row 0 starts at
// 0X2BCD00, the last word of piece data/new_13f888. Readers, all indexing it as 0x20-byte rows from g_agadgetdef: ShopMenu_UpdateBlot (+0x4),
// ShopMenu_Update, GetShopRowPrice and GetShopInfoText (+0x8), FGadgetOnSale (+0x10), GetShopRowName (+0x14), GetGadgetMenuText (+0x14,
// +0x18, +0x1C); outside the shop UpdateJtGadgets reads +0x0 (the slot state it passes to SetJtGadgetSlotState) and +0xC (the power it
// compares with GetJtPower), SpendJtGadgetPower +0xC (the power it subtracts) and SetMeterState +0xC (shown when above 0). The header
// still names +0x0 and +0xC as byte arrays, so their words are written as their little-endian bytes. Splat's `D_90`/`D_C0` words in this
// range are string ids (0x90-0xC3 among sidName/sidDesc), not addresses.
#include "shopmenu.h"

// data-ok: typed from ShopMenu_UpdateBlot, GetShopRowPrice, GetGadgetMenuText, FGadgetOnSale, UpdateJtGadgets (0x20-byte rows), retail's bytes at 0X2BCD00
GADGETDEF g_agadgetdef[0x2B] = {
    {-1, 0, 0, 0, 0, 0, 0, 0},
    {-1, 0, 0, 0, 0, 0, 0, 0},
    {-1, 0, 0, 0, 0, 0, 0, 0},
    {-1, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0, 0, 0, 0},
    {2, 8, 200, 0, 1, 129, 130, 209},
    {2, 8, 500, 5, 2, 131, 132, 205},
    {2, 8, 550, 5, 3, 133, 134, 204},
    {2, 8, 1000, 15, 4, 135, 136, 205},
    {2, 8, 1050, 20, 5, 137, 138, 209},
    {2, 8, 1200, 1, 6, 139, 140, 208},
    {2, 8, 1700, 20, 7, 141, 142, 204},
    {2, 8, 2000, 25, 8, 143, 144, 205},
    {2, 9, 400, 10, 1, 147, 148, 205},
    {2, 9, 400, 0, 2, 149, 150, 212},
    {-1, 9, 750, 0, 3, 151, 152, 206},
    {-1, 9, 900, 0, 4, 153, 154, 206},
    {2, 9, 2100, 20, 8, 155, 156, 214},
    {2, 9, 1400, 10, 6, 157, 158, 205},
    {2, 9, 1500, 15, 7, 159, 160, 205},
    {2, 9, 1150, 25, 5, 161, 162, 205},
    {2, 7, 300, 30, 1, 163, 164, 205},
    {2, 7, 600, 0, 2, 165, 166, 215},
    {2, 7, 650, 1, 3, 167, 168, 208},
    {2, 7, 600, 5, 4, 169, 170, 216},
    {-1, 7, 600, 0, 5, 171, 172, 211},
    {-1, 7, 1300, 0, 6, 173, 174, 210},
    {1, 7, 1600, 2, 7, 175, 176, 208},
    {2, 7, 1900, 0, 8, 177, 178, 205},
    {2, 7, 0, 0, -1, 179, 180, 205},
    {-1, 7, 0, 0, -1, 181, 182, 205},
    {2, 7, 0, 10, -1, 183, 184, 205},
    {2, 7, 0, 10, -1, 185, 186, 205},
    {2, 7, 0, 10, -1, 187, 188, 205},
    {-1, 7, 0, 0, -1, 189, 190, 206},
    {2, 7, 0, 25, -1, 191, 192, 216},
    {2, 7, 0, 15, -1, 193, 194, 216},
    {2, 7, 0, 20, -1, 195, 196, 205},
    {2, 7, 0, 3, -1, 197, 198, 208},
    {2, 7, 0, 5, -1, 199, 200, 209},
    {1, 7, 0, 1, -1, 201, 202, 208},
};

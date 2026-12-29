// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file).
// Read by ShopMenu_Update, GetShopInfoText, GetLootRowPrice, GetLootRowName (all index it by loot id < 0x40, three-int records) and
// BindTextCarriedName (by a carried object's kind index): price (coins paid back when selling, shown in the shop), sidName (string id of
// the loot's name) and a third int no reader loads.
#include "types.h"

typedef struct LOOT {
    s32 price;
    s32 sidName;
    s32 field_0x8;
} LOOT;

// data-ok: typed from GetLootRowPrice, GetLootRowName and ShopMenu_Update
LOOT g_alootrow[64] = {
    {11, 228, 1114},
    {19, 229, 1115},
    {27, 230, 1116},
    {17, 231, 1117},
    {40, 232, 1118},
    {60, 233, 1119},
    {14, 234, 1120},
    {31, 235, 1121},
    {44, 236, 1122},
    {22, 237, 1123},
    {49, 238, 1124},
    {71, 239, 1125},
    {29, 240, 1126},
    {54, 241, 1127},
    {84, 242, 1128},
    {32, 243, 1129},
    {62, 244, 1130},
    {97, 245, 1131},
    {41, 246, 1132},
    {79, 247, 1133},
    {120, 248, 1134},
    {39, 249, 1135},
    {81, 250, 1136},
    {122, 251, 1137},
    {45, 252, 1138},
    {91, 253, 1139},
    {137, 254, 1140},
    {42, 255, 1141},
    {84, 256, 1142},
    {127, 257, 1143},
    {0, 258, 1150},
    {0, 259, 1151},
    {0, 260, 1152},
    {0, 261, 1147},
    {0, 262, 1148},
    {0, 263, 1149},
    {178, 264, 1144},
    {183, 265, 1145},
    {232, 266, 1146},
    {153, 267, 1153},
    {205, 268, 1154},
    {246, 269, 1155},
    {249, 270, 1156},
    {307, 271, 1157},
    {354, 272, 1158},
    {352, 273, 1159},
    {402, 274, 1160},
    {447, 275, 1161},
    {451, 276, 1162},
    {504, 277, 1163},
    {553, 278, 1164},
    {546, 279, 1165},
    {601, 280, 1166},
    {652, 281, 1167},
    {605, 282, 1168},
    {654, 283, 1169},
    {704, 284, 1170},
    {647, 285, 1171},
    {701, 286, 1172},
    {748, 287, 1173},
    {699, 288, 1174},
    {752, 289, 1175},
    {803, 290, 1176},
    {726, 291, 1177}
};

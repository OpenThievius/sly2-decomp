// SPDX-License-Identifier: GPL-3.0-or-later
/* the goals a crowd member's animation machine can have, from the wildest cheer down */
#define OID_CHEER_HIGH 0x626
#define OID_CHEER_MIDDLE 0x627
#define OID_CHEER_LOW 0x628

/* The crowd goal of a cheer level, -1 for none. */
extern "C" int OidFromICheer(int cheer) {
    switch (cheer) {
    case 0: return OID_CHEER_HIGH;
    case 1: return OID_CHEER_MIDDLE;
    case 2: return OID_CHEER_LOW;
    }
    return -1;
}

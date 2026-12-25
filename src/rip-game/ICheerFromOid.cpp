// SPDX-License-Identifier: GPL-3.0-or-later
/* the goals a crowd member's animation machine can have, from the wildest cheer down */
#define OID_CHEER_HIGH 0x626
#define OID_CHEER_MIDDLE 0x627
#define OID_CHEER_LOW 0x628

/* The cheer level of a crowd goal, -1 for another object. */
extern "C" int ICheerFromOid(int oid) {
    switch (oid) {
    case OID_CHEER_HIGH: return 0;
    case OID_CHEER_MIDDLE: return 1;
    case OID_CHEER_LOW: return 2;
    }
    return -1;
}

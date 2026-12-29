/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ORBIT (src/bbmark-blend/). C++ only. */
#ifndef SLY2_ORBIT_H
#define SLY2_ORBIT_H
struct JT;

/* Sly's orbit part: the player it moves around the focused guard */
struct ORBIT {
    /* 0x0 */ JT *pjt;
    /* 0x4 */ int side;
    /* 0x8 */ float t;
    /* 0xC */ int sideActive;
    /* 0x10 */ void *apaseg[2];
};

#endif

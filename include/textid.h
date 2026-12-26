/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Text ids (PchzStringFromId) per version (AGENTS.md "PAL source"): PAL's ids from 0x6D up to 0xE3 that the sources read are US's plus
   one. Written as the US id plus TEXT_ID_SHIFT. C and C++. */
#ifndef SLY2_TEXTID_H
#define SLY2_TEXTID_H

#ifdef VERSION_EU
#define TEXT_ID_SHIFT 1
#else
#define TEXT_ID_SHIFT 0
#endif

#endif

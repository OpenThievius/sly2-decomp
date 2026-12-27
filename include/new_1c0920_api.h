/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_NEW_1C0920_API_H
#define SLY2_NEW_1C0920_API_H

extern "C" {
void LeaveFrameBufferMode(int unused);
void SetFrameBufferMode(int bufmode);
}

#endif

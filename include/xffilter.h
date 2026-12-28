/* SPDX-License-Identifier: GPL-3.0-or-later */
/* XFFILTER, what func_00131B60 picks transforms by. C++ only. */
#ifndef SLY2_XFFILTER_H
#define SLY2_XFFILTER_H
/* which transforms of an object: an id and a dof, -1 for any */
struct XFFILTER {
    int id;
    int dof;
};
#endif

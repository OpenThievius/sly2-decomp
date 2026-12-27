/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Indexes in the table of Splice built-ins, for the functions that serve more than one. C++ only. */
#ifndef SLY2_SPLICEBUILTINS_H
#define SLY2_SPLICEBUILTINS_H
enum {
    BUILTIN_ADD_OBJECT_OPTION = 0x6C,
    BUILTIN_ENSURE_OBJECT_OPTION = 0x6D,
    BUILTIN_SET_OBJECT_OPTION = 0x6E,
    BUILTIN_GET_OBJECT_OPTION = 0x6F,
    BUILTIN_HIT_TEST_OBJECTS = 0x7B,
    BUILTIN_HIT_TEST_OBJECTS_FIRST = 0x7C
};
#endif

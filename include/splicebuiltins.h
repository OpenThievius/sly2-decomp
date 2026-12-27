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

/* the tag of an empty list */
#define SCRIPT_TAG_EMPTY_LIST ((TAGK)0)
/* heads an expression that gives its operand unevaluated */
#define SCRIPT_FORM_QUOTE ((TAGK)0x12)

/* The index of CallScriptMathFunction's table of one-float math functions. */
enum UFOK {
    SCRIPT_MATH_SQUARE_ROOT,
    SCRIPT_MATH_SINE,
    SCRIPT_MATH_COSINE,
    SCRIPT_MATH_TANGENT,
    SCRIPT_MATH_ARC_SINE,
    SCRIPT_MATH_ARC_COSINE,
    SCRIPT_MATH_ARC_TANGENT,
    SCRIPT_MATH_WRAP_ANGLE
};
struct CRef;
CRef CallScriptMathFunction(CRef *, UFOK);
#endif

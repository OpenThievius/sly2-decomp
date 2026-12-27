/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The tags of a Splice value below TAGK_S32 (cref.h): the empty list, the words that open a special form, and the marker ahead of a
   lambda's rest formal. The names are ours, from what RefEval, RefEvalApply and RefEvalLambda do with each. C and C++. */
#ifndef SLY2_SPLICETOKENS_H
#define SLY2_SPLICETOKENS_H

enum SCRIPTTOKEN {
    SCRIPTTOKEN_EmptyList = 0x0,
    SCRIPTTOKEN_Set = 0x1,
    SCRIPTTOKEN_Define = 0x2,
    SCRIPTTOKEN_Assert = 0x5,
    SCRIPTTOKEN_Operand = 0x6, /* EvalScriptOperand: the value of its one operand */
    SCRIPTTOKEN_If = 0x7,
    SCRIPTTOKEN_Or = 0x8,
    SCRIPTTOKEN_And = 0x9,
    SCRIPTTOKEN_Cond = 0xA,
    SCRIPTTOKEN_Case = 0xC,
    SCRIPTTOKEN_Let = 0xD,
    SCRIPTTOKEN_While = 0xE,
    SCRIPTTOKEN_Lambda = 0xF,
    SCRIPTTOKEN_Begin = 0x10,
    SCRIPTTOKEN_Nil = 0x11,    /* gives no value */
    SCRIPTTOKEN_Quote = 0x12,  /* gives its operand unevaluated */
    SCRIPTTOKEN_Rest = 0x14
};
#endif

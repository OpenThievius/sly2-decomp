#include "sly2.h"
#include "cref.h"
// How CompareScriptNumbers compares its two numbers.
enum ScriptComparison {
    SCRIPT_COMPARE_LESS,
    SCRIPT_COMPARE_LESS_OR_EQUAL,
    SCRIPT_COMPARE_GREATER,
    SCRIPT_COMPARE_GREATER_OR_EQUAL
};

// Compares two numbers, each an int or a float, as floats; `result` becomes the bool.
extern "C" CRef *CompareScriptNumbers(CRef *result, const CRef *arguments, int comparison, int unused, int resultWhenUnknown)
{
    float operands[2];
    for (int index = 0; index < 2; ++index) {
        if (arguments[index].m_tagk == TAGK_F32)
            operands[index] = arguments[index].m_tag.m_g;
        else
            operands[index] = (float)arguments[index].m_tag.m_n;
    }
    int isTrue;
    switch (comparison) {
    case SCRIPT_COMPARE_LESS:
        isTrue = operands[0] < operands[1];
        break;
    case SCRIPT_COMPARE_LESS_OR_EQUAL:
        isTrue = operands[0] <= operands[1];
        break;
    case SCRIPT_COMPARE_GREATER:
        isTrue = operands[0] > operands[1];
        break;
    case SCRIPT_COMPARE_GREATER_OR_EQUAL:
        isTrue = operands[0] >= operands[1];
        break;
    default:
        isTrue = resultWhenUnknown;
    }
    result->m_tag.m_n = isTrue;
    result->m_tagk = TAGK_Bool;
    return result;
}

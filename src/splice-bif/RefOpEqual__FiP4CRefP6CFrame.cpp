#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef CompareScriptValues(CRef *, CRef *);

// Script built-in: whether two values are equal, lists and procedures compared by their contents.
CRef RefOpEqual__FiP4CRefP6CFrame(int count, CRef *arguments, CFrame *frame)
{
    return CompareScriptValues(&arguments[0], &arguments[1]);
}

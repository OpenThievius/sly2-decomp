#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef bevy_splice_bif_ref_equal(CRef *, CRef *);

// Script built-in: whether two values are equal, lists and procedures compared by their contents.
CRef RefOpEqual__FiP4CRefP6CFrame(int count, CRef *arguments, CFrame *frame)
{
    return bevy_splice_bif_ref_equal(&arguments[0], &arguments[1]);
}

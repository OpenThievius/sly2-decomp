#include "sly2.h"

// VECTOR's assignment from a VU_VECTOR passed by value.
extern "C" QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value)
{
    *self = value;
    return self;
}

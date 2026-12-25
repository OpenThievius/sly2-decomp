#include "types.h"

// VU_VECTOR's constructor from a VECTOR: copies the quadword.
s128 *__9VU_VECTORRC6VECTOR(s128 *self, s128 *vector) {
    *self = *vector;
    return self;
}

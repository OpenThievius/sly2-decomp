// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"

/* sets an empty reference, counting it on the object */
extern "C" {
void InitBasicRef(BASIC **ppref, BASIC *pobject) {
    if (pobject != 0)
        pobject->OnAdd();
    *ppref = pobject;
}

}

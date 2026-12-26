#include "so.h"
#include "xf.h"
extern "C" XF *func_001F4C58(SO *object, int oid, int kind) {
    XF *xf;
    int index;
    int count;

    count = object->cxf;
    index = 0;
    if (count > 0) {
        xf = object->axf;
        do {
            index++;
            if (xf->id == oid) {
                if (xf->dof == kind) {
                    return xf;
                }
            }
            xf++;
        } while (index < count);
    }
    return 0;
}

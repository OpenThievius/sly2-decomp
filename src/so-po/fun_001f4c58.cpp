#include "so.h"
#include "xf.h"
/* the object's transform with this id and degrees of freedom, 0 without one */
extern "C" XF *func_001F4C58(SO *pso, int oid, int dof) {
    for (int index = 0; index < pso->cxf; index++) {
        XF *xf = &pso->axf[index];
        if (xf->id == oid && xf->dof == dof)
            return xf;
    }
    return 0;
}

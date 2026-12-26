#include "types.h"
#include "mathexception.h"
extern "C" {
double dpcmp(double, double);
int matherr(MATHEXCEPTION *error) {
    dpcmp(error->firstArgument, error->firstArgument);
    return 0;
}
}

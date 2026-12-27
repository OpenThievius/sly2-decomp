#include "types.h"
#include "mathexception.h"
extern "C" {
int dpcmp(double a, double b);
int matherr(MATHEXCEPTION *error) {
    dpcmp(error->firstArgument, error->firstArgument);
    return 0;
}
}

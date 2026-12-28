#include "types.h"
extern "C" s64 func_00234580(const char *text, char **end, int base);

extern "C" int AtoiPchz(char *string) {
    return (int)func_00234580(string, 0, 10);
}

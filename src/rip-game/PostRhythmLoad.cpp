#include "types.h"
#include "pmfarg.h"
struct UL { u64 v; } __attribute__((packed));
extern "C" {
float PostLoLoad();
void QueueSwCallback(char *, int, PMFARG, int);
extern char B_003DD490[];
extern const UL D_002A5010;
void PostRhythmLoad(int arg0) {
    PostLoLoad();
    QueueSwCallback(B_003DD490, arg0, PMF_ARG(D_002A5010, D_002A5010.v), 0);
}
}

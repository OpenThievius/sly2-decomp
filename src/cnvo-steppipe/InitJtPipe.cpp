#include "types.h"
#include "jtpipe.h"
struct Limit { float first; int second; float third; };
/* JTPIPE under its own name, so InitJtPipe keeps its symbol */
struct JtPipe : JTPIPE {};

void InitJtPipe(JtPipe *pipe, int owner)
{
    Limit *limitA = (Limit *)&pipe->foot;
    Limit *limitB = (Limit *)&pipe->hand;
    pipe->pjt = (JT *)owner;
    pipe->state = -1;
    limitA->first = 45.0f;
    limitA->third = 40.0f;
    limitA->second = 0;
    limitB->first = 45.0f;
    limitB->third = -20.0f;
    limitB->second = 0;
}

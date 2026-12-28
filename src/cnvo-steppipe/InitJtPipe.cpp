#include "types.h"
#include "jtpipe.h"
/* JTPIPE under its own name, so InitJtPipe keeps its symbol */
struct JtPipe : JTPIPE {};

extern "C" void InitJtPipe(JtPipe *pipe, int pjt)
{
    VECTOR *pposFoot = (VECTOR *)&pipe->foot;
    VECTOR *pposHand = (VECTOR *)&pipe->hand;
    pipe->pjt = (JT *)pjt;
    pipe->state = JTPIPES_Nil;
    pposFoot->x = 45.0f;
    pposFoot->z = 40.0f;
    pposFoot->y = 0.0f;
    pposHand->x = 45.0f;
    pposHand->z = -20.0f;
    pposHand->y = 0.0f;
}

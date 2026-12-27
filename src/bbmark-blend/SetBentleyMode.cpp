#include "bentley.h"
extern "C" {
void SetBentleyState(BENTLEY *, int);
void SetBentleyMode(BENTLEY *pbentley, unsigned int mode)
{
    switch (mode) {
    case 0: SetBentleyState(pbentley, 0); break;
    case 1: SetBentleyState(pbentley, 2); break;
    case 2: SetBentleyState(pbentley, 3); break;
    case 3: SetBentleyState(pbentley, 4); break;
    case 4: SetBentleyState(pbentley, 9); break;
    case 5: SetBentleyState(pbentley, 10); break;
    case 6: SetBentleyState(pbentley, 11); break;
    case 7: SetBentleyState(pbentley, 12); break;
    case 8: SetBentleyState(pbentley, 13); break;
    }
}
}

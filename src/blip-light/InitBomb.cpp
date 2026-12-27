#include "bomb.h"
#include "sw.h"
extern "C" const float RO_002BC9C8;
struct SO;
extern "C" void InitSo(SO *so);
extern "C" const float RO_002A4B08;

extern "C" void InitBomb(BOMB *pbomb)
{
    InitSo(pbomb);
    unsigned grfSw = pbomb->grfSw;
    pbomb->tDetonate = RO_002A4B08;
    pbomb->radius = RO_002BC9C8;
    pbomb->radiusJt = RO_002BC9C8;
    pbomb->field_0x1E0 = 1;
    pbomb->field_0x150 = 0;
    pbomb->field_0x1EC = 0x100;
    pbomb->field_0x1F0 = -10;
    /* the flags, or the world table's entry for the object once AddSwGrfEntry has made one (bit 0 set until then) */
    if (!(grfSw & 1))
        pbomb->pgrfentry->grf |= 2;
    else
        pbomb->grfSw = grfSw | 2;
    pbomb->pbombOwner = pbomb;
}

#include "rip.h"
#include "clock.h"
extern "C" void RemoveRip(void *);

#ifdef __mips__
struct B8 { char b[8]; };
struct OBJ { virtual void v0(); int pad; };
typedef void (OBJ::*PMF)(void *);

struct SMI { u8 unknown_0x0[0x60]; B8 pmf; };
#else
#include "dprize.h"
struct OBJ;
typedef RIPHUDSPOTPARAM SMI;
#endif
struct SMACK : RIP {
    SMI *info;
    OBJ *target;
    void *arg;
};

void UpdateSmack(SMACK *smack, float dt)
{
    if (smack->dtLifetime < g_2dded0.t - smack->tStart) {
#ifdef __mips__
        PMF pmf;
        *(B8 *)&pmf = smack->info->pmf;
        (smack->target->*pmf)(smack->arg);
#else
        /* the block holds the whole PMF (RIPHUDSPOTPARAM); both variants name a plain function (index -1) */
        const PMF *pmf = &smack->info->pmf;
        if (pmf->index != -1)
            __builtin_trap();
        ((void (*)(void *, void *))pmf->pfn_or_delta2.pfn)((char *)smack->target + pmf->delta, smack->arg);
#endif
        RemoveRip(smack);
    }
}

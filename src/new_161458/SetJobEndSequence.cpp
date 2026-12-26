#include "types.h"
#include "blot.h"
#include "grfentry.h"
#include "job.h"
extern "C" {
void ClearHandsOff(void *, int);
int FTaskComplete(TASK *);
void SetHandsOff(void *, int);
void func_001A6CA8(JOB *, int);
void PlayBlotSpriteLabel(BLOT *, int);
extern char B_003DD490[];
extern float g_2dded0[];
void SetJobEndSequence(JOB *self, int arg1) {
    if (self->field_0xC4 == arg1) return;
    if (self->field_0xC4 == 0) {
        self->field_0xC0 = 0;
        for (int index = 0; index < self->ptaskEnd->cdep; index++) {
            TASK *ptask = self->ptaskEnd->adep[index];
            if (ptask->plo != 0) {
                self->field_0xC0 = ptask;
                break;
            }
        }
        if (self->field_0xC0 != 0) {
            int dep;
            for (dep = 0; dep < ((TASK *)self->field_0xC0)->cprereq; dep++) {
                TASK *ptaskPrereq = ((TASK *)self->field_0xC0)->aprereq[dep];
                if (ptaskPrereq == self->ptaskEnd) continue;
                if (FTaskComplete(ptaskPrereq) == 0) {
                    self->field_0xC0 = 0;
                    break;
                }
            }
        }
        func_001A6CA8(self, 1);
        {
            sptr raw = self->grfSw;
            if ((raw ^ 1) & 1)
                ((GRFENTRY *)raw)->grf |= 0x102;
            else
                self->grfSw = raw | 0x102;
        }
        SetHandsOff(B_003DD490 + 0, 2);
    }
    self->field_0xC4 = arg1;
    self->tEndState = g_2dded0[0];
    switch (arg1) {
    case 0: {
        BLOT *pblotEnd = (BLOT *)self->field_0xBC;
        if (pblotEnd != 0) {
            pblotEnd->Hide();
        }
        BLOT *pblotComplete = (BLOT *)self->field_0xB8;
        if (pblotComplete != 0) {
            pblotComplete->Hide();
        }
        func_001A6CA8(self, 2);
        {
            sptr raw = self->grfSw;
            if ((raw ^ 1) & 1)
                ((GRFENTRY *)raw)->grf = (s32)((GRFENTRY *)raw)->grf & ~0x102;
            else
                self->grfSw = raw & ~0x102;
        }
        ClearHandsOff(B_003DD490, 2);
        return;
    }
    case 1: {
        BLOT *pblotComplete = (BLOT *)self->field_0xB8;
        pblotComplete->Select(-1);
        PlayBlotSpriteLabel((BLOT *)self->field_0xB8, self->field_0xB0);
        return;
    }
    case 3: {
        BLOT *pblotEnd = (BLOT *)self->field_0xBC;
        pblotEnd->Select(-1);
        return;
    }
    case 2:
        PlayBlotSpriteLabel((BLOT *)self->field_0xB8, self->field_0xB4);
        break;
    }
}
}

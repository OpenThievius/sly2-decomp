#include "blot.h"
struct SW;
extern "C" {
void Blot_Show(BLOT *, int);
void SetHandsOff(SW *, int);
void PlayBlotSpriteLabel(BLOT *blot, int label);
extern SW B_003DD490;

void PromptBlot_Show(RESTARTBLOT *pblot, int labelStart) {
    if (pblot->cur == -1) {
        Blot_Show(pblot, labelStart);
        SetHandsOff(&B_003DD490, 0);
        pblot->field_0x110 = 1;
        PlayBlotSpriteLabel(pblot, 0x33A);
    }
}
}

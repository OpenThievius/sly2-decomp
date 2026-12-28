// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "button.h"
struct AMB;
extern "C" AMB *NewEmitter(s32 sfxid);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
void SetBtnButtons__FP3BTN7BUTTONS(BTN *, int);
void TriggerBtn(BTN *pbtn)
{
    pbtn->pbutton->HandleSpliceEvent(5, 0, 0, 0, 0);
    if (pbtn->field_0x9C == 0) {
        BUTTON *pbutton = pbtn->pbutton;
        void *pamb = NewEmitter(2);
        SetEmitterUnpositioned((AMB *)pamb, pbutton);
    }
    RunBtnAsegs(pbtn, 0);
    if (pbtn->field_0xA4 == 0)
        SetBtnButtons__FP3BTN7BUTTONS(pbtn, 2);
    pbtn->pbutton->PostMessage(6, pbtn);
}

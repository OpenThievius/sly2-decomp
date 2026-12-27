#include "button.h"
#include "clock.h"
extern "C" {
void TriggerBtn(BTN *);
void UntriggerBtn(BTN *);
void SetBtnButtons__FP3BTN7BUTTONS(BTN *self, int buttons) {
    int oldButtons = self->buttons;
    if (oldButtons != buttons) {
        int trigger = (oldButtons == 0) && (buttons == 1);
        int untrigger = (oldButtons != -1) && (buttons == 0);
        self->buttons = buttons;
        self->tButtons = g_2dded0.t;
        if (trigger) TriggerBtn(self);
        if (untrigger) UntriggerBtn(self);
    }
}
}

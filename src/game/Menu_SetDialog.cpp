#include "clock.h"
#include "sly2.h"
#include "menu.h"
#define SINGLE_MAX 3.402823466e+38f
extern "C" float g_dtMenuDialog;
struct AMB;
extern "C" AMB *NewEmitter(s32 sfxid);
struct AMB;
struct LO;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" void Menu_SetDialog(MENU *self, int kind, int arg)
{
    self->dialogArg = arg;
    self->dialogKind = kind;
    switch (kind) {
    case MENUDIALOG_None:
        self->tDialogEnd = -10.0f;
        break;
    case MENUDIALOG_Question:
        self->tDialogEnd = SINGLE_MAX;
        SetEmitterUnpositioned(NewEmitter(MENUSFX_Buy), 0);
        break;
    case MENUDIALOG_Notice:
    default:
        self->tDialogEnd = g_2dded0.tReal + g_dtMenuDialog;
        SetEmitterUnpositioned(NewEmitter(MENUSFX_Refuse), 0);
        break;
    }
}

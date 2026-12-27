#include "button.h"
extern "C" {
void PostAshLoad(ASHLIST *pashlist, BUTTON *pbutton);
void PostBtnLoad(BTN *pbtn) {
    ASHLIST *pashlist = &pbtn->ashOn;
    for (unsigned iash = 0; iash < 2; iash++) {
        PostAshLoad(pashlist, pbtn->pbutton);
        pashlist++;
    }
}
}

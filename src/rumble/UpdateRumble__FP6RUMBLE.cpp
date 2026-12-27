// SPDX-License-Identifier: GPL-3.0-or-later
#include "rumble.h"
#include "rumblepattern.h"
extern float g_2ddf10;
extern "C" int scePadSetActDirect(int, int, unsigned char *);
void SetRumbleRums(RUMBLE *, RUMS);

void UpdateRumble(RUMBLE *prumble)
{
    float dt = g_2ddf10;
    switch (prumble->rums) {
    case RUMS_Actuating: {
        float dtRumbleNow = prumble->dtRumble;
        if (dtRumbleNow > 0.0f) {
            float dtRuminsLeft = prumble->dtRumins - dt;
            prumble->dtRumins = dtRuminsLeft;
            if (dtRuminsLeft <= 0.0f) {
                prumble->irumins += 1;
                if (prumble->irumins >= prumble->prumpat->crumins)
                    prumble->irumins = 0;
                unsigned char actuators[2];
                actuators[0] = prumble->prumpat->arumins[prumble->irumins].actuators[0];
                actuators[1] = prumble->prumpat->arumins[prumble->irumins].actuators[1];
                scePadSetActDirect(prumble->nPort, prumble->nSlot, actuators);
                prumble->dtRumins = prumble->prumpat->arumins[prumble->irumins].duration;
            }
            prumble->dtRumble -= dt;
        } else {
            SetRumbleRums(prumble, RUMS_StoppingToIdle);
        }
        break;
    }
    case RUMS_StoppingToIdle:
    case RUMS_StoppingToOff: {
        float dtRuminsNow = prumble->dtRumins;
        if (dtRuminsNow > 0.0f) {
            StopRumbleActuators(prumble);
            prumble->dtRumins -= dt;
        } else {
            SetRumbleRums(prumble, (RUMS)(prumble->rums == RUMS_StoppingToIdle));
        }
        break;
    }
    }
}

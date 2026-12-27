#include "sly2.h"
#include "coin.h"
struct DPRIZE;
extern "C" void InitDprize(DPRIZE *dprize);
extern "C" void InitCoin__FP4COIN(COIN *coin)
{
    InitDprize(coin);
    coin->field_0x1D8 = 35.0f;
    coin->field_0x1DC = 40.0f;
    coin->field_0x1D0 = 250.0f;
    coin->field_0x1D4 = 50.0f;
    coin->field_0x1E4 = 0.6f;
    coin->field_0x1E0 = 0.75f;
    coin->waitMin = 8.0f;
    coin->waitMax = 10.0f;
}

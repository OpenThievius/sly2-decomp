// SPDX-License-Identifier: GPL-3.0-or-later
/* an animation channel that holds one value */
struct CONSTANTCHANNEL {
    int field_0x0;
    float value;
};

/* The channel's value and rate of change, for whichever is asked: the value never changes. */
extern "C" void EvaluateConstantChannel(CONSTANTCHANNEL *channel, float *value, float *rate)
{
    if (value != 0)
        *value = channel->value;
    if (rate != 0)
        *rate = 0.0f;
}

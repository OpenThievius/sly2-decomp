// SPDX-License-Identifier: GPL-3.0-or-later
/* a dancer (dancer.h's DANCER): the handle of the animation it plays */
struct Dancer { char unknown_0x0[0x408]; char animationHandle[4]; };
extern "C" void ApplyAsegToHandle(float, float, void *, Dancer *, unsigned, char *);

/* Plays an animation on the dancer from its start at normal speed; none stops the one it plays. */
void PlayDancerAnim(Dancer *dancer, void *animation, unsigned flags)
{
    ApplyAsegToHandle(0.0f, 1.0f, animation, dancer, flags | 1, dancer->animationHandle);
}

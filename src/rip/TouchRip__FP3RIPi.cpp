// SPDX-License-Identifier: GPL-3.0-or-later
struct RIP;
extern "C" void RemoveRip();

/* Ends an effect that is inside its target. */
void TouchRip__FP3RIPi(RIP *, int insideTarget) {
    if (insideTarget) RemoveRip();
}

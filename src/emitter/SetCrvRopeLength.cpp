// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" void *PattachCrv(void *curve, int wake);
extern "C" void SetRopeSimLength(void *rope, float length);

/* Sets the length of the rope simulation attached to a curve. */
extern "C" void SetCrvRopeLength(void *curve, float length)
{
    SetRopeSimLength(PattachCrv(curve, 1), length);
}

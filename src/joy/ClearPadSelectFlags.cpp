// SPDX-License-Identifier: GPL-3.0-or-later
extern int g_grfPadSelect; // the pad-select flags
void UpdateGrfjoytFromGrfusr__Fv();

// Gives the controller back for the given flags and updates which readers see it.
extern "C" void ClearPadSelectFlags(int flags)
{
    g_grfPadSelect &= ~flags;
    UpdateGrfjoytFromGrfusr__Fv();
}

// SPDX-License-Identifier: GPL-3.0-or-later
extern int B_002DFBC4; // the pad-select flags
void UpdateGrfjoytFromGrfusr__Fv();

// Gives the controller back for the given flags and updates which readers see it.
extern "C" void ClearPadSelectFlags(int flags)
{
    B_002DFBC4 &= ~flags;
    UpdateGrfjoytFromGrfusr__Fv();
}

#include "cref.h"
#include "new_1d7780_api.h"

// RO_002A8A78 is the string "episodeBest", the key of the save value read here.
extern "C" {
extern const char RO_002A8A78[];

s32 NEpisodeBest(void)
{
    return GetSaveValueByName(RO_002A8A78, 0).m_tag.m_n;
}
}

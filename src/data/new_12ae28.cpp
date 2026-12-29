// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2CA900-0X2CA9F0 (piece data/new_12ae28), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void EvaluateAcrb();
extern "C" void EvaluateAcrc();
extern "C" void LoadAcrbFromBrx();
extern "C" void LoadAcrcFromBrx();
extern "C" void bevy_anim_keys_axis_segment();
extern "C" void func_0012B4F0();
extern "C" void SetAcrcXfSegment();
extern "C" void SetAcrbXfSegment();
extern "C" void LoadAcrblFromBrx();
extern "C" void SetAcrblXfSegment();
extern "C" void EvaluateAcrbl();
extern "C" void LoadAcrbAxisFromBrx();
extern "C" void EvaluateAcrbAxis();
extern "C" void LoadAcrblAxisFromBrx();
extern "C" void SetAcrblAxisXfSegment();
extern "C" void EvaluateAcrblAxis();
extern "C" void func_0023C820();

// data-ok: retail's bytes at 0X2CA900
void *D_002CA900[10] = {0, 0, 0, (void *)LoadAcrblAxisFromBrx, 0, (void *)SetAcrblAxisXfSegment, 0, (void *)EvaluateAcrblAxis, 0, 0};

// data-ok: retail's bytes at 0X2CA928
void *D_002CA928[10] = {0, 0, 0, (void *)LoadAcrbAxisFromBrx, 0, (void *)bevy_anim_keys_axis_segment, 0, (void *)EvaluateAcrbAxis, 0, 0};

// data-ok: retail's bytes at 0X2CA950
void *D_002CA950[10] = {0, 0, 0, (void *)LoadAcrblFromBrx, 0, (void *)SetAcrblXfSegment, 0, (void *)EvaluateAcrbl, 0, 0};

// data-ok: retail's bytes at 0X2CA978
void *g_vtableAcrb[10] = {0, 0, 0, (void *)LoadAcrbFromBrx, 0, (void *)SetAcrbXfSegment, 0, (void *)EvaluateAcrb, 0, 0};

// data-ok: retail's bytes at 0X2CA9A0
void *g_vtableAcrc[20] = {0, 0, 0, (void *)LoadAcrcFromBrx, 0, (void *)SetAcrcXfSegment, 0, (void *)EvaluateAcrc, 0, 0, 0, 0, 0, (void *)func_0012B4F0, 0, (void *)func_0023C820, 0, (void *)func_0023C820, 0, 0};

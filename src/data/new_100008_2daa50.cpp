// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2DAA50-0X2DAF30 (piece data/new_100008_2daa50), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void AddLo();
extern "C" void AddLoHierarchy();
extern "C" void Blot_Hide();
extern "C" void Blot_Show();
extern "C" void CLo_Clone();
extern "C" void CReturnZeroLo();
extern "C" void ClearLoGrfField();
extern "C" void CloneLoVirtual();
extern "C" void DrawBlotMovie();
extern "C" void FReturnFalseLo();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void InitLo();
extern "C" void func_00211E40();
extern "C" void JobBlot_PostLoad();
extern "C" void JobBlot_Update();
extern "C" void LO_PmatWorld();
extern "C" void LO_SetCloneId();
extern "C" void LoadBlotFromBrx();
extern "C" void OnLoAdd__FP2LO();
extern "C" void PostBlotLoad();
extern "C" void PostLoMessage();
extern "C" void PromptBlot_Init();
extern "C" void PromptBlot_Show();
extern "C" void RemoveAloHierarchy();
extern "C" void RemoveLo();
extern "C" void RemoveLoHierarchy();
extern "C" void SetLoGrfField();
extern "C" void SetLoParent();
extern "C" void SetLoPosMatFromLo();
extern "C" void SetLoPosMatFromXf();
extern "C" void UpdateBlotMovie();
extern "C" void bevy_jobs_restart_current();
extern "C" void bevy_world_loads_b5_apply_xform();
extern "C" void PclassinfoPromptBlot();
extern "C" void func_00114210();
extern "C" void PclassinfoJobBlot();
extern "C" void func_00132B08();
extern "C" void UpdateLoRoot();
extern "C" void func_001A5E80();
extern "C" void func_001A5EE0();
extern "C" void func_001A6110();
extern "C" void func_001A6118();
extern "C" void VecLoVelocity();
extern "C" void func_001A6130();
extern "C" void VecLoAngularVelocity();
extern "C" void func_001A6148();
extern "C" void AddLoGrfEntry();
extern "C" void PxfLoIdentity();
extern "C" void SetLoRadius();
extern "C" void LO_SetGrfzon();
extern "C" void func_001A6E80();
extern "C" void func_001A6EF0();
extern "C" void func_001A6EF8();
extern "C" void SetLoGrfzonFromLo();
extern "C" void func_001CB5C8();
extern "C" void func_00210330();
extern "C" void func_0022FBD8();

// data-ok: retail's bytes at 0X2DAA50
void *D_002DAA50[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114210, 0, (void *)func_00211E40, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadBlotFromBrx, 0, (void *)PostBlotLoad, 0, (void *)UpdateBlotMovie, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)DrawBlotMovie, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)Blot_Show, 0, (void *)Blot_Hide, 0, 0};

// data-ok: retail's bytes at 0X2DABF0
void *g_vtablePromptBlot[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoPromptBlot, 0, (void *)PromptBlot_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadBlotFromBrx, 0, (void *)PostBlotLoad, 0, (void *)bevy_jobs_restart_current, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)DrawBlotMovie, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)PromptBlot_Show, 0, (void *)Blot_Hide, 0, 0};

// data-ok: retail's bytes at 0X2DAD90
void *g_vtableJobBlot[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoJobBlot, 0, (void *)InitLo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadBlotFromBrx, 0, (void *)JobBlot_PostLoad, 0, (void *)JobBlot_Update, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)DrawBlotMovie, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)Blot_Show, 0, (void *)Blot_Hide, 0, 0};

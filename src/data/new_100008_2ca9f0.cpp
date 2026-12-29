// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2CA9F0-0X2CAB90 (piece data/new_100008_2ca9f0), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void AddLo();
extern "C" void ApplyXfmProxy();
extern "C" void CReturnZeroLo();
extern "C" void Camobj_AddFocalUser();
extern "C" void Camobj_AddLoHierarchy();
extern "C" void Camobj_PgFocalLength();
extern "C" void Camobj_PostLoLoad();
extern "C" void Camobj_RemoveFocalUser();
extern "C" void Camobj_RemoveLoHierarchy();
extern "C" void ClearLoGrfField();
extern "C" void CloneLoVirtual();
extern "C" void CloneXfm();
extern "C" void FUN_0012a860();
extern "C" void GetXfmAngularVelocity();
extern "C" void GetXfmMatWorld();
extern "C" void GetXfmVelocity();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void InitAccmiss__FP7ACCMISS();
extern "C" void LO_SetCloneId();
extern "C" void LoadXfmFromBrx();
extern "C" void OnLoAdd__FP2LO();
extern "C" void PostLoMessage();
extern "C" void RemoveAloHierarchy();
extern "C" void RemoveLo();
extern "C" void RotateXfmToMat();
extern "C" void SetLoGrfField();
extern "C" void SetLoPosMatFromLo();
extern "C" void SetLoPosMatFromXf();
extern "C" void SetXfmParent();
extern "C" void TranslateXfmToPos();
extern "C" void UpdateLo();
extern "C" void func_00113CD0();
extern "C" void func_00132B08();
extern "C" void UpdateLoRoot();
extern "C" void func_001A5E80();
extern "C" void func_001A5ED8();
extern "C" void func_001A5EE0();
extern "C" void func_001A6130();
extern "C" void func_001A6148();
extern "C" void AddLoGrfEntry();
extern "C" void SetLoRadius();
extern "C" void LO_SetGrfzon();
extern "C" void func_001A6E80();
extern "C" void SetLoGrfzonFromLo();
extern "C" void func_001CB5C8();
extern "C" void func_00210330();
extern "C" void func_0022FBD8();
extern "C" void CloneXfmXfRef();
extern "C" void PxfGetXfmLocal();

// data-ok: retail's bytes at 0X2CA9F0
void *g_vtableAccmiss[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113CD0, 0, (void *)InitAccmiss__FP7ACCMISS, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)Camobj_AddLoHierarchy, 0, (void *)Camobj_RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)Camobj_PostLoLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneXfm, 0, (void *)SetLoRadius, 0, (void *)Camobj_PgFocalLength, 0, (void *)Camobj_AddFocalUser, 0, (void *)Camobj_RemoveFocalUser, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

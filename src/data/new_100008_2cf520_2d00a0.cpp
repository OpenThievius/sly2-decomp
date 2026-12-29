// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2D00A0-0X2D2918 (piece data/new_100008_2cf520), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ALO_SetCloneId();
extern "C" void AddLo();
extern "C" void AddLoHierarchy();
extern "C" void AddSoGravityAcceleration();
extern "C" void AddSoLoHierarchy();
extern "C" void AddSoWaterAcceleration();
extern "C" void AdjustSoXpVelocity();
extern "C" void ApplyXfmProxy();
extern "C" void AttachCrv_Clone();
extern "C" void AttachCrv_FGetWrapRange();
extern "C" void AttachCrv_GetParam();
extern "C" void AttachCrv_GetPosFromParam();
extern "C" void AttachCrv_GetRandomPos();
extern "C" void AttachCrv_Init();
extern "C" void AttachCrv_OnAdd();
extern "C" void AttachCrv_OnRemove();
extern "C" void AttachCrv_PostLoad();
extern "C" void AttachCyl_Clone();
extern "C" void AttachCyl_GetParam();
extern "C" void AttachCyl_GetPosFromParam();
extern "C" void AttachCyl_GetRandomPos();
extern "C" void AttachCyl_Init();
extern "C" void AttachCyl_OnAdd();
extern "C" void AttachCyl_OnRemove();
extern "C" void AttachCyl_PostLoad();
extern "C" void AttachFlat_Clone();
extern "C" void AttachFlat_GetPosFromParam();
extern "C" void AttachFlat_Init();
extern "C" void AttachFlat_OnAdd();
extern "C" void AttachFlat_OnRemove();
extern "C" void AttachFlat_PostLoad();
extern "C" void AttachPt_GetAimPos();
extern "C" void AttachPt_OnAdd();
extern "C" void AttachPt_OnRemove();
extern "C" void AttachZone_GetAimPos();
extern "C" void AttachZone_GetRandomPos();
extern "C" void AttachZone_OnAdd();
extern "C" void AttachZone_OnRemove();
extern "C" void CReturnZeroLo();
extern "C" void CSo_LoadFromBrx();
extern "C" void Chaser_AccelToward();
extern "C" void Chaser_AdjustNewXp();
extern "C" void Chaser_FTakeHit();
extern "C" void Chaser_HandleMessage();
extern "C" void Chaser_Init();
extern "C" void Chaser_OnAdd();
extern "C" void Chaser_PostLoad();
extern "C" void Chaser_Reset();
extern "C" void Chaser_ResetToNone();
extern "C" void Chaser_Update();
extern "C" void ClearLoGrfField();
extern "C" void CloneAloHierarchy();
extern "C" void CloneHbsk__FP4HBSKT0();
extern "C" void CloneLoVirtual();
extern "C" void ClonePo();
extern "C" void CloneXfm();
extern "C" void FAbsorbHbskWkr();
extern "C" void FIgnoreHbskIntersection();
extern "C" void FIgnoreSoIntersection();
extern "C" void FInvulnerablePo();
extern "C" void FIsSoLocked();
extern "C" void FPointInAloParts();
extern "C" void FReturnFalseLo();
extern "C" void FUN_0012a860();
extern "C" void GetSoAngularVelocityVec();
struct CPDEFI;
struct SO;
void GetSoCpdefi(SO *pso, float dt, CPDEFI *pcpdefi);
extern "C" void GetSoVelocityVec();
extern "C" void GetXfmAngularVelocity();
extern "C" void GetXfmMatWorld();
extern "C" void GetXfmVelocity();
extern "C" void GoalAnimLeap_Deactivate();
extern "C" void GoalAnimLeap_FHandleMessage();
extern "C" void GoalAnimLeap_Update();
extern "C" void GoalAnim_FHandleMessage();
extern "C" void GoalAnim_Update();
extern "C" void GoalBrain_Activate();
extern "C" void GoalBrain_FHandleMessage();
extern "C" void GoalBrain_Init();
extern "C" void GoalBrain_Update();
extern "C" void GoalFollowCrvAnim_Init();
extern "C" void GoalFollowCrvAnim_SetState();
extern "C" void GoalFollowCrvAnim_Update();
extern "C" void GoalFollowCrv_Activate();
extern "C" void GoalFollowCrv_Init();
extern "C" void GoalFollowCrv_SetState();
extern "C" void GoalFollowCrv_Update();
extern "C" void GoalGrab_Activate();
extern "C" void GoalGrab_Init();
extern "C" void GoalHit_Activate();
extern "C" void GoalHit_Deactivate();
extern "C" void GoalHit_Update();
extern "C" void GoalIdle_Activate();
extern "C" void GoalIdle_Deactivate();
extern "C" void GoalIdle_Init();
extern "C" void GoalIdle_Update();
extern "C" void GoalJump_Activate();
extern "C" void GoalKnockDown_Activate();
extern "C" void GoalNotice_Update();
extern "C" void Goal_Deactivate();
extern "C" void Goal_FHandleMessage();
extern "C" void Goal_FillVjoy();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void HandlePoMessage();
extern "C" void InitHbsk__FP4HBSK();
extern "C" void LO_SetCloneId();
extern "C" void LiftPt_OnGrab();
extern "C" void LoadCrvFromBrx();
extern "C" void LoadPoFromBrx();
extern "C" void LoadVolumeFromBrx();
extern "C" void LoadXfmFromBrx();
extern "C" void MatchSoOtherObject();
extern "C" void Member_FGetWrapRange();
extern "C" void Member_GetParam();
extern "C" void Member_GetPosFromParam();
extern "C" void Member_GetRandomPos();
extern "C" void Mount_AccelToward();
extern "C" void Mount_FTakeHit();
extern "C" void Mount_Init();
extern "C" void Mount_OnPoActive();
extern "C" void Mount_PostLoad();
extern "C" void Mount_Reset();
extern "C" void Mount_ResetState();
extern "C" void Mount_Update();
extern "C" void OnHbskAdd();
extern "C" void OnHbskPoolClaim();
extern "C" void OnHbskRemove();
extern "C" void OnLoAdd__FP2LO();
extern "C" void OnPoActive();
extern "C" void PmatWorldSo();
extern "C" void PostLoMessage();
extern "C" void PostScriptMessage();
extern "C" void PostSoLoad();
extern "C" void PoxaAllocSo();
extern "C" void PresetHbskAccel__FP4HBSKf();
extern "C" void ProjectSoTransform();
extern "C" void PvtGetCidB1();
extern "C" void PvtGetCidB2();
extern "C" void PvtGetCidB3();
extern "C" void PvtGetCidB7();
extern "C" void PxfFromAloRef();
extern "C" void RemoveLo();
extern "C" void RemoveLoHierarchy();
extern "C" void RemoveSoLoHierarchy();
extern "C" void RotateSoToMat();
extern "C" void RotateXfmToMat();
extern "C" void SetLoGrfField();
extern "C" void SetLoPosMatFromLo();
extern "C" void SetLoPosMatFromXf();
extern "C" void SetPoPlayable();
extern "C" void SetSoAngularVelocityVec();
extern "C" void SetSoParent();
extern "C" void SetSoVelocityVec();
extern "C" void SetXfmParent();
extern "C" void SoHit_Kill();
extern "C" void Swarm_AbsorbTouch();
extern "C" void Swarm_AddSoCustomXps();
extern "C" void Swarm_AdjustNewXp();
extern "C" void Swarm_FTakeHit();
extern "C" void Swarm_Init();
extern "C" void Swarm_PostLoad();
extern "C" void Swarm_Render();
extern "C" void Swarm_Reset();
extern "C" void Swarm_Update();
extern "C" void Swarm_UpdateBounds();
extern "C" void TranslateSoToPos();
extern "C" void TranslateXfmToPos();
extern "C" void UntriggerDialog__FP6DIALOG();
extern "C" void UpdateAloXfWorldHierarchy();
extern "C" void UpdateLo();
extern "C" void UpdateSo();
extern "C" void UpdateSoBounds();
extern "C" void UpdateSoRoot();
extern "C" void bevy_physics_driver_1f9e70();
extern "C" void func_00113AD0();
extern "C" void func_00113BC0();
extern "C" void func_00113C30();
extern "C" void func_00113C40();
extern "C" void func_00113C50();
extern "C" void func_00113C70();
extern "C" void PclassinfoSoHit();
extern "C" void PclassinfoMount();
extern "C" void PclassinfoChaser();
extern "C" void func_00113EB0();
extern "C" void func_00113EC0();
extern "C" void PclassinfoSwarm();
extern "C" void PclassinfoHbsk();
extern "C" void PclassinfoGoalBrain();
extern "C" void PclassinfoGoalAnim();
extern "C" void func_001143F0();
extern "C" void PclassinfoGoalTrack();
extern "C" void PclassinfoGoalHit();
extern "C" void func_00114420();
extern "C" void func_00114430();
extern "C" void PclassinfoGoalKnockDown();
extern "C" void PclassinfoGoalReact();
extern "C" void PclassinfoGoalNotice();
extern "C" void PclassinfoGoalFollowCrv();
extern "C" void PclassinfoGoalFollowCrvAnim();
extern "C" void PclassinfoGoalIdle();
extern "C" void PclassinfoGoalJump();
extern "C" void PclassinfoGoalStand();
extern "C" void PclassinfoGoalFlinch();
extern "C" void func_00114510();
extern "C" void func_00132B08();
extern "C" void GoalAnim_Init();
extern "C" void GoalAnim_Activate();
extern "C" void GoalAnim_Deactivate();
extern "C" void func_00174EA0();
extern "C" void GoalAnim_UpdateMotion();
extern "C" void GoalAnim9E_Init();
extern "C" void GoalAnim9E_Activate();
extern "C" void GoalAnim9E_Deactivate();
extern "C" void GoalAnim9E_FHandleMessage();
extern "C" void GoalTrack_Init();
extern "C" void GoalTrack_Activate();
extern "C" void GoalTrack_Update();
extern "C" void GoalTrack_Deactivate();
extern "C" void GoalTrack_FHandleMessage();
extern "C" void GoalReact_Init();
extern "C" void GoalReact_Activate();
extern "C" void GoalReact_Deactivate();
extern "C" void GoalReact_Update();
extern "C" void GoalReact_FHandleMessage();
extern "C" void GoalNotice_Init();
extern "C" void GoalNotice_Activate();
extern "C" void GoalNotice_Deactivate();
extern "C" void GoalHitA1_Init();
extern "C" void GoalHitA1_Activate();
extern "C" void GoalHitA2_Init();
extern "C" void GoalHitA2_Activate();
extern "C" void GoalHitA2_Deactivate();
extern "C" void GoalKnockDown_Init();
extern "C" void GoalKnockDown_Deactivate();
extern "C" void GoalJump_Init();
extern "C" void GoalJump_Deactivate();
extern "C" void GoalJump_Update();
extern "C" void GoalFlinch_Init();
extern "C" void GoalFlinch_Activate();
extern "C" void GoalFlinch_Deactivate();
extern "C" void GoalFlinch_Update();
extern "C" void GoalStun_Init();
extern "C" void GoalStun_Activate();
extern "C" void GoalStun_Deactivate();
extern "C" void GoalStun_Update();
extern "C" void func_0017B578();
extern "C" void GoalStand_Init();
extern "C" void GoalStand_Activate();
extern "C" void GoalStand_Deactivate();
extern "C" void GoalStand_Update();
extern "C" void GoalStand_FHandleMessage();
extern "C" void GoalB2_Init();
extern "C" void GoalB2_Activate();
extern "C" void GoalB2_Deactivate();
extern "C" void GoalB2_Update();
extern "C" void GoalAlertStand_Init();
extern "C" void GoalAlertStand_Activate();
extern "C" void GoalAlertStand_Deactivate();
extern "C" void GoalAlertStand_Update();
extern "C" void GoalGotoTarget_Init();
extern "C" void GoalGotoTarget_Deactivate();
extern "C" void GoalGotoTarget_Activate();
extern "C" void GoalGotoTarget_Update();
extern "C" void SoHit_Init();
extern "C" void SoHit_RemoveLoHierarchy();
extern "C" void SoHit_PostLoad();
extern "C" void SoHit_OnAdd();
extern "C" void SoHit_AdjustNewXp();
extern "C" void SoHit_FTakeHit();
extern "C" void SoHit_ResetState();
extern "C" void SoHitTurner_Init();
extern "C" void SoHitTurner_Update();
extern "C" void SoHitTurner_AdjustNewXp();
extern "C" void Grab_Init();
extern "C" void Grab_PostLoad();
extern "C" void Grab_Update();
extern "C" void Grab_Reset();
extern "C" void func_00182778();
extern "C" void func_00182D70();
extern "C" void func_00182E78();
extern "C" void AttachCyl_FGetWrapRange();
extern "C" void AttachPt_Init();
extern "C" void AttachPt_PostLoad();
extern "C" void AttachPt_OnGrab();
extern "C" void func_00184238();
extern "C" void LiftPt_Init();
extern "C" void LiftPt_PostLoad();
extern "C" void AttachZone_Init();
extern "C" void AttachZone_PostLoad();
extern "C" void UpdateLoRoot();
extern "C" void func_001A5E80();
extern "C" void func_001A5ED8();
extern "C" void func_001A5EE0();
extern "C" void func_001A6130();
extern "C" void func_001A6148();
extern "C" void SetLoRadius();
extern "C" void LO_SetGrfzon();
extern "C" void SetAloGrfzon();
extern "C" void func_001A6E80();
extern "C" void func_001A6EF0();
extern "C" void func_001A6EF8();
extern "C" void func_001C3ED0();
extern "C" void FIsPoAvailable();
extern "C" void SendPoHealthPowerMessage();
extern "C" void SetLoGrfzonFromLo();
extern "C" void func_001CB5C8();
extern "C" void SO_OnPoolRelease();
extern "C" void ProjectCrvTransform();
extern "C" void func_001EEFA0();
extern "C" void func_001EEFB8();
extern "C" void SetSoGrfField();
extern "C" void ClearSoGrfField();
extern "C" void SetSoRadius();
extern "C" void InitSoPhysDefaults();
extern "C" void SetSoRender();
extern "C" void RenderSoSelf();
extern "C" void RenderSoAll();
extern "C" void RemoveSoHierarchy();
extern "C" void AddSoHierarchy();
extern "C" void func_001F3FB0();
extern "C" void TransformSoByMatrix();
extern "C" void MatchSoXfMotion();
extern "C" void RemapSoXfRef();
extern "C" void QueueSoContactCallback();
extern "C" void func_001F4FA8();
extern "C" void AdjustSoNewXp();
extern "C" void func_001F4FB8();
extern "C" void func_001F4FC0();
extern "C" void func_001F5988();
extern "C" void func_001F5990();
extern "C" void func_001F5998();
extern "C" void AbsorbSoContactWkrs();
extern "C" void ApplySoPendingVelocity();
extern "C" void ApplySoPendingDisplacement();
extern "C" void GetSoVelocityAtPos();
extern "C" void func_00210330();
extern "C" void func_002297F0();
extern "C" void func_0022FBD8();
extern "C" void CloneXfmXfRef();
extern "C" void PxfGetXfmLocal();
extern "C" void AttachCrv_GetLo();
extern "C" void AttachCyl_GetLo();
extern "C" void AttachFlat_GetLo();
extern "C" void Hbsk_GetLo();
extern "C" void AttachPt_GetLo();
extern "C" void AttachZone_GetLo();

// data-ok: retail's bytes at 0X2D00A0
void *g_vtableGoalGotoTarget[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB7, 0, (void *)GoalGotoTarget_Init, 0, (void *)GoalGotoTarget_Activate, 0, (void *)GoalGotoTarget_Deactivate, 0, (void *)GoalGotoTarget_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0120
void *D_002D0120[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB3, 0, (void *)GoalAlertStand_Init, 0, (void *)GoalAlertStand_Activate, 0, (void *)GoalAlertStand_Deactivate, 0, (void *)GoalAlertStand_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D01A0
void *D_002D01A0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB2, 0, (void *)GoalB2_Init, 0, (void *)GoalB2_Activate, 0, (void *)GoalB2_Deactivate, 0, (void *)GoalB2_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0220
void *g_vtableGoalStand[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalStand, 0, (void *)GoalStand_Init, 0, (void *)GoalStand_Activate, 0, (void *)GoalStand_Deactivate, 0, (void *)GoalStand_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)GoalStand_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D02A0
void *D_002D02A0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalFlinch, 0, (void *)GoalFlinch_Init, 0, (void *)GoalFlinch_Activate, 0, (void *)GoalFlinch_Deactivate, 0, (void *)GoalFlinch_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0320
void *g_vtableGoalJump[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalJump, 0, (void *)GoalJump_Init, 0, (void *)GoalJump_Activate, 0, (void *)GoalJump_Deactivate, 0, (void *)GoalJump_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D03A0
void *g_vtableGoalGrab[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB1, 0, (void *)GoalGrab_Init, 0, (void *)GoalGrab_Activate, 0, (void *)GoalAnimLeap_Deactivate, 0, (void *)GoalAnimLeap_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_0017B578, 0, (void *)GoalAnimLeap_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0420
void *D_002D0420[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114510, 0, (void *)GoalStun_Init, 0, (void *)GoalStun_Activate, 0, (void *)GoalStun_Deactivate, 0, (void *)GoalStun_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D04A0
void *g_vtableGoalBrain[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalBrain, 0, (void *)GoalBrain_Init, 0, (void *)GoalBrain_Activate, 0, (void *)Goal_Deactivate, 0, (void *)GoalBrain_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)GoalBrain_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0520
void *g_vtableGoalIdle[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalIdle, 0, (void *)GoalIdle_Init, 0, (void *)GoalIdle_Activate, 0, (void *)GoalIdle_Deactivate, 0, (void *)GoalIdle_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D05A0
void *g_vtableGoalNotice[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalNotice, 0, (void *)GoalNotice_Init, 0, (void *)GoalNotice_Activate, 0, (void *)GoalNotice_Deactivate, 0, (void *)GoalNotice_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0620
void *g_vtableGoalReact[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalReact, 0, (void *)GoalReact_Init, 0, (void *)GoalReact_Activate, 0, (void *)GoalReact_Deactivate, 0, (void *)GoalReact_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)GoalReact_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D06A0
void *g_vtableGoalFollowCrvAnim[34] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalFollowCrvAnim, 0, (void *)GoalFollowCrvAnim_Init, 0, (void *)GoalFollowCrv_Activate, 0, (void *)Goal_Deactivate, 0, (void *)GoalFollowCrvAnim_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, (void *)GoalFollowCrvAnim_SetState, 0, 0};

// data-ok: retail's bytes at 0X2D0728
void *g_vtableGoalFollowCrv[34] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalFollowCrv, 0, (void *)GoalFollowCrv_Init, 0, (void *)GoalFollowCrv_Activate, 0, (void *)Goal_Deactivate, 0, (void *)GoalFollowCrv_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, (void *)GoalFollowCrv_SetState, 0, 0};

// data-ok: retail's bytes at 0X2D07B0
void *g_vtableGoalTrack[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalTrack, 0, (void *)GoalTrack_Init, 0, (void *)GoalTrack_Activate, 0, (void *)GoalTrack_Deactivate, 0, (void *)GoalTrack_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalTrack_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0830
void *D_002D0830[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114430, 0, (void *)GoalHitA2_Init, 0, (void *)GoalHitA2_Activate, 0, (void *)GoalHitA2_Deactivate, 0, (void *)GoalHit_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D08B0
void *D_002D08B0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalKnockDown, 0, (void *)GoalKnockDown_Init, 0, (void *)GoalKnockDown_Activate, 0, (void *)GoalKnockDown_Deactivate, 0, (void *)GoalHit_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0930
void *D_002D0930[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114420, 0, (void *)GoalHitA1_Init, 0, (void *)GoalHitA1_Activate, 0, (void *)GoalHit_Deactivate, 0, (void *)GoalHit_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D09B0
void *g_vtableGoalHit[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalHit, 0, (void *)GoalAnim_Init, 0, (void *)GoalHit_Activate, 0, (void *)GoalHit_Deactivate, 0, (void *)GoalHit_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0A30
void *D_002D0A30[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_001143F0, 0, (void *)GoalAnim9E_Init, 0, (void *)GoalAnim9E_Activate, 0, (void *)GoalAnim9E_Deactivate, 0, (void *)GoalAnim_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim9E_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0AB0
void *g_vtableGoalAnim[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalAnim, 0, (void *)GoalAnim_Init, 0, (void *)GoalAnim_Activate, 0, (void *)GoalAnim_Deactivate, 0, (void *)GoalAnim_Update, 0, (void *)GoalAnim_UpdateMotion, 0, (void *)func_00174EA0, 0, (void *)GoalAnim_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0B30
void *g_vtableSwarm[170] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)PclassinfoSwarm, 0, (void *)Swarm_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)SoHit_RemoveLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)Swarm_PostLoad, 0, (void *)Swarm_Update, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)Swarm_Render, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SoHit_OnAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)Swarm_UpdateBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)Swarm_AdjustNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)Swarm_AddSoCustomXps, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_00182778, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)Swarm_FTakeHit, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)Swarm_AbsorbTouch, 0, (void *)Swarm_Reset, 0, 0};

// data-ok: retail's bytes at 0X2D0DD8
void *D_002D0DD8[170] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)func_00113EC0, 0, (void *)Grab_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)SoHit_RemoveLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)Grab_PostLoad, 0, (void *)Grab_Update, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SoHit_OnAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)SoHit_AdjustNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)SoHit_FTakeHit, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)SoHit_Kill, 0, (void *)Grab_Reset, 0, 0};

// data-ok: retail's bytes at 0X2D1080
void *g_vtableChaser[170] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)Chaser_HandleMessage, 0, (void *)PclassinfoChaser, 0, (void *)Chaser_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)Chaser_ResetToNone, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)Chaser_PostLoad, 0, (void *)Chaser_Update, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)Chaser_OnAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)Chaser_AdjustNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)Chaser_AccelToward, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)Chaser_FTakeHit, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)SoHit_Kill, 0, (void *)Chaser_Reset, 0, 0};

// data-ok: retail's bytes at 0X2D1328
void *D_002D1328[170] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)func_00113EB0, 0, (void *)SoHitTurner_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)SoHit_RemoveLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)SoHit_PostLoad, 0, (void *)SoHitTurner_Update, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SoHit_OnAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)SoHitTurner_AdjustNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)UntriggerDialog__FP6DIALOG, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)SoHit_FTakeHit, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)SoHit_Kill, 0, (void *)SoHit_ResetState, 0, 0};

// data-ok: retail's bytes at 0X2D15D0
void *g_vtableMount[170] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)PclassinfoMount, 0, (void *)Mount_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)Mount_Reset, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)Mount_PostLoad, 0, (void *)Mount_Update, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SoHit_OnAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)SoHit_AdjustNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)Mount_AccelToward, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)Mount_FTakeHit, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)Mount_OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)SoHit_Kill, 0, (void *)Mount_ResetState, 0, 0};

// data-ok: retail's bytes at 0X2D1878
void *g_vtableSoHit[170] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)PclassinfoSoHit, 0, (void *)SoHit_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)SoHit_RemoveLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)SoHit_PostLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SoHit_OnAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)SoHit_AdjustNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)SoHit_FTakeHit, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)SoHit_Kill, 0, (void *)SoHit_ResetState, 0, 0};

// data-ok: retail's bytes at 0X2D1B20
void *D_002D1B20[16] = {(void *)0xfed0, 0, 0, (void *)Member_FGetWrapRange, 0, (void *)Member_GetParam, (void *)0xfed0, (void *)AttachZone_GetAimPos, 0, (void *)func_00182D70, (void *)0xfed0, (void *)AttachZone_GetRandomPos, (void *)0xfed0, (void *)AttachZone_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D1B60
void *D_002D1B60[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113BC0, 0, (void *)AttachZone_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadVolumeFromBrx, 0, (void *)AttachZone_PostLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)AttachZone_OnRemove, 0, (void *)AttachZone_OnAdd, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneXfm, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D1D00
void *D_002D1D00[106] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113C50, 0, (void *)LiftPt_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)LiftPt_PostLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)AttachPt_OnRemove, 0, (void *)AttachPt_OnAdd, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneXfm, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, (void *)LiftPt_OnGrab, 0, 0};

// data-ok: retail's bytes at 0X2D1EA8
void *D_002D1EA8[16] = {(void *)0xff20, 0, 0, (void *)Member_FGetWrapRange, 0, (void *)Member_GetParam, (void *)0xff20, (void *)AttachPt_GetAimPos, (void *)0xff20, (void *)func_00184238, 0, (void *)Member_GetRandomPos, (void *)0xff20, (void *)AttachPt_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D1EE8
void *D_002D1EE8[106] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113C40, 0, (void *)AttachPt_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)AttachPt_PostLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)AttachPt_OnRemove, 0, (void *)AttachPt_OnAdd, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneXfm, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, (void *)AttachPt_OnGrab, 0, 0};

// data-ok: retail's bytes at 0X2D2090
void *D_002D2090[16] = {(void *)0xfeb0, 0, 0, (void *)Member_FGetWrapRange, 0, (void *)Member_GetParam, 0, (void *)Member_GetPosFromParam, 0, (void *)func_00182D70, 0, (void *)Member_GetRandomPos, (void *)0xfeb0, (void *)Hbsk_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D20D0
void *g_vtableHbsk[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoHbsk, 0, (void *)InitHbsk__FP4HBSK, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)CSo_LoadFromBrx, 0, (void *)PostSoLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)OnHbskRemove, 0, (void *)OnHbskAdd, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnHbskPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneHbsk__FP4HBSKT0, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreHbskIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetHbskAccel__FP4HBSKf, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbHbskWkr, 0, 0};

// data-ok: retail's bytes at 0X2D2338
void *D_002D2338[16] = {(void *)0xff20, 0, 0, (void *)Member_FGetWrapRange, 0, (void *)Member_GetParam, (void *)0xff20, (void *)AttachFlat_GetPosFromParam, 0, (void *)func_00182D70, 0, (void *)Member_GetRandomPos, (void *)0xff20, (void *)AttachFlat_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D2378
void *D_002D2378[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113C70, 0, (void *)AttachFlat_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)AttachFlat_PostLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)AttachFlat_OnRemove, 0, (void *)AttachFlat_OnAdd, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)AttachFlat_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D2518
void *D_002D2518[16] = {(void *)0xff20, 0, (void *)0xff20, (void *)AttachCyl_FGetWrapRange, (void *)0xff20, (void *)AttachCyl_GetParam, (void *)0xff20, (void *)AttachCyl_GetPosFromParam, 0, (void *)func_00182D70, (void *)0xff20, (void *)AttachCyl_GetRandomPos, (void *)0xff20, (void *)AttachCyl_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D2558
void *D_002D2558[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113C30, 0, (void *)AttachCyl_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)AttachCyl_PostLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)AttachCyl_OnRemove, 0, (void *)AttachCyl_OnAdd, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)AttachCyl_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D26F8
void *D_002D26F8[16] = {(void *)0xfe70, 0, (void *)0xfe70, (void *)AttachCrv_FGetWrapRange, (void *)0xfe70, (void *)AttachCrv_GetParam, (void *)0xfe70, (void *)AttachCrv_GetPosFromParam, 0, (void *)func_00182D70, (void *)0xfe70, (void *)AttachCrv_GetRandomPos, (void *)0xfe70, (void *)AttachCrv_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D2738
void *D_002D2738[120] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113AD0, 0, (void *)AttachCrv_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadCrvFromBrx, 0, (void *)AttachCrv_PostLoad, 0, (void *)UpdateLo, 0, (void *)ProjectCrvTransform, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)AttachCrv_OnRemove, 0, (void *)AttachCrv_OnAdd, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)AttachCrv_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0, 0, 0, 0, (void *)Member_FGetWrapRange, 0, (void *)Member_GetParam, 0, (void *)Member_GetPosFromParam, 0, (void *)func_00182D70, 0, (void *)Member_GetRandomPos, 0, (void *)func_00182E78, 0, 0};

// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2AC880-0X2BAAE8 (piece data/brx), one global per Splat label as scripts/build/make_data_files.py wrote them,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).
// Every global is an option record (include/eopid.h, 0x28 bytes), as the readers show: RefGetPeopid, RefSetPeopid and
// LoadOptionFromBrx; the SPLOPT tables (src/rodata/start.cpp) point at them. The PS2 build keeps the words as Splat cut them; a host
// (no __mips__, 64-bit pointers, 16-byte PMF) gets each record as an EOPID with the same values (#else below).

extern "C" void AddSensorLo();
extern "C" void AddSpawnerOffset();
extern "C" void AddStgActionShow();
extern "C" void CHitClingingGuard();
extern "C" void CidGetBasic();
extern "C" void FAsegaGone();
extern "C" void FEndTaskComplete();
extern "C" void FGadgetObjCanStick();
extern "C" void FGadgetObjKept();
extern "C" void FGetVolbtnPushObjectsWithinList();
extern "C" void FHitFxGone();
extern "C" void FIsCurrentJob();
extern "C" void FIsCurrentTask();
extern "C" void FIsJsgActive();
extern "C" void FIsPoSwFocus();
extern "C" void FIsPoSwFocusBase();
extern "C" void IsEffectSpawnerHeld();
extern "C" void FReconTargetDone();
extern "C" void FSwHandsOff();
extern "C" void FTaskComplete();
extern "C" void GetEmitterBlipmk();
extern "C" void GetEmitterRipt();
extern "C" void GetJtPower();
extern "C" void GetLoEulerDegrees();
extern "C" void GetPoVjoyMode();
extern "C" void GetSmaCur();
extern "C" void GetSmaGoal();
extern "C" void GetSoDvGravity();
extern "C" void GetSoNoXpsAll();
extern "C" void GetOscillatorWavelength();
extern "C" void InferExpl();
extern "C" void LootId();
extern "C" void PattachCrv();
extern "C" void PemitbEnsureEmitter();
extern "C" void PemitblipEnsureEmitter();
extern "C" void PemitripEnsureEmitter();
extern "C" void PloLeased();
extern "C" void PmatLoWorld();
extern "C" void PosLoWorld();
extern "C" void PpoSwFocus();
extern "C" void PpoSwFocusBase();
extern "C" void PpoolFromLoClone();
extern "C" void Proxy_PsndDefault();
extern "C" void GetOrCreateSoundParams();
extern "C" void GetCurrentOscillatorWobble();
extern "C" void GetCurrentOscillatorWave();
extern "C" void RefAddBrkTouchObject();
extern "C" void RefAddDancerMove();
extern "C" void RefAddGuardPost();
extern "C" void RefAddHubEntry();
extern "C" void RefAddJsgEvent1F();
extern "C" void RefAddJsgEvent20();
extern "C" void RefAddJsgEvent21();
extern "C" void RefAddJsgEvent24_Flag();
extern "C" void RefAddJsgEvent24_NoFlag();
extern "C" void RefAddJsgEvent25();
extern "C" void RefAddJsgEvent26();
extern "C" void RefAddJsgEvent27();
extern "C" void RefAddJsgEvent28();
extern "C" void RefAddJsgEvent2B();
extern "C" void RefAddRhythmCrowd();
extern "C" void RefAddVehicleAxle();
extern "C" void RefAddVehicleGun();
extern "C" void RefAddVehicleWheel();
extern "C" void RefAddWaypointNode();
extern "C" void RefAddWrBendNoise();
extern "C" void RefAddWrBendWarp();
extern "C" void RefAddWrCircleWarp();
extern "C" void RefCAmmoVehicle();
extern "C" void RefCall1800D8();
extern "C" void RefCall180478();
extern "C" void RefCallAddBarrierClass();
extern "C" void RefCallAddBarrierObject();
extern "C" void RefCallAddBeam();
extern "C" void RefCallAddGeom();
extern "C" void RefCallAddGuardAimOid();
extern "C" void RefCallAddGuardAimOidResolve();
extern "C" void RefCallAddJobAnim();
extern "C" void RefCallAddJobCompleteEvent();
extern "C" void RefCallAddJobFailEvent();
extern "C" void RefCallAddJobToggle();
extern "C" void RefCallAddJsgContext();
extern "C" void RefCallAddJsgKind43();
extern "C" void RefCallAddJsgKind44();
extern "C" void RefCallAddJsgKind46();
extern "C" void RefCallAddLootDef();
extern "C" void RefCallAddLootDefGlob();
extern "C" void RefCallAddObject();
extern "C" void RefCallAddPhys();
extern "C" void RefCallAddScriptAseg();
extern "C" void RefCallAddScriptGoto();
extern "C" void RefCallAddScriptJump();
extern "C" void RefCallAddScriptLabel();
extern "C" void RefCallAddSeqRecord57();
extern "C" void RefCallAddSeqRecord58();
extern "C" void RefCallAddSeqRecord59();
extern "C" void RefCallAddSeqRecord5a();
extern "C" void RefCallAddSeqSignal();
extern "C" void RefCallAddStgActionDisablePart();
extern "C" void RefCallAddStgActionEnablePart();
extern "C" void RefCallAddStgActionHide();
extern "C" void RefCallAddStgActionHideGlob();
extern "C" void RefCallAddStgActionPostJob();
extern "C" void RefCallAddStgActionRumble();
extern "C" void RefCallAddStgActionShake();
extern "C" void RefCallAddStgActionShowGlob();
extern "C" void RefCallAddStgActionSound();
extern "C" void RefCallAddStgSwitchClass();
extern "C" void RefCallAddStgSwitchStage();
extern "C" void RefCallAddTaskAnim();
extern "C" void RefCallAddTaskRequest();
extern "C" void RefCallAddTaskToggle();
extern "C" void RefCallAddWrSwivelNoise();
extern "C" void RefCallApplyMusic();
extern "C" void RefCallApplyWithFilter();
extern "C" void RefCallAttachLo();
extern "C" void RefCallAttachPtAddRsmg();
extern "C" void RefCallAttachPtAddTaskStateRequest();
extern "C" void RefCallBinocAnchor();
extern "C" void RefCallBinocCut();
extern "C" void RefCallBinocFocus();
extern "C" void RefCallBinocPos();
extern "C" void RefCallBinocZoom();
extern "C" void RefCallCallAnimation();
extern "C" void RefCallCallSequence();
extern "C" void RefCallCallSplice();
extern "C" void RefCallCatch();
extern "C" void RefCallCheckSphere();
extern "C" void RefCallClearAloSelectedOid();
extern "C" void RefCallClearGuardAimObjects();
extern "C" void RefCallClearJsg();
extern "C" void RefCallClearLootDef();
extern "C" void RefCallClearSeqSignal();
extern "C" void RefCallClearSignals();
extern "C" void RefCallClimb();
extern "C" void RefCallCompleteJob();
extern "C" void RefCallConfrontCamera();
extern "C" void RefCallContinueAmb();
extern "C" void RefCallCrawl();
extern "C" void RefCallCrfodbSetLootId();
extern "C" void RefCallCut();
extern "C" void RefCallCutCamera();
extern "C" void RefCallDamage();
extern "C" void RefCallDanceInterlude();
extern "C" void RefCallDanceMove();
extern "C" void RefCallDecrementCounter();
extern "C" void RefCallDecrementCounterB();
extern "C" void RefCallDeferLoRemove();
extern "C" void RefCallDequeueStream();
extern "C" void RefCallDestroyThread();
extern "C" void RefCallDetonateGadgetObj();
extern "C" void RefCallDisableAloPart();
extern "C" void RefCallDropBomb();
extern "C" void RefCallDtStream();
extern "C" void RefCallEnableAloPart();
extern "C" void RefCallEndConfrontCamera();
extern "C" void RefCallEndGesture();
extern "C" void RefCallEndThread();
extern "C" void RefCallEnsureLeasedObject();
extern "C" void RefCallEnsureOptionBasicNull();
extern "C" void RefCallEnsureOptionBool();
extern "C" void RefCallEnsureOptionClq();
extern "C" void RefCallEnsureOptionFloat();
extern "C" void RefCallEnsureOptionInt();
extern "C" void RefCallEnsureOptionInt_132d88();
extern "C" void RefCallEnsureOptionLm();
extern "C" void RefCallEnsureOptionVector();
extern "C" void RefCallExplode();
extern "C" void RefCallExplodeOvr();
extern "C" void RefCallFCanLease();
extern "C" void RefCallFIsBasicDerivedFrom();
extern "C" void RefCallFLoHasOid();
extern "C" void RefCallFSeqSignal();
extern "C" void RefCallFStateAccepted();
extern "C" void RefCallFStreamPlaying();
extern "C" void RefCallFVjoyButtonHeld();
extern "C" void RefCallFVjoyButtonPressed();
extern "C" void RefCallFadeAloIn();
extern "C" void RefCallFadeAloOut();
extern "C" void RefCallFailJob();
extern "C" void RefCallForceTaskActive();
extern "C" void RefCallForceTaskLocked();
extern "C" void RefCallForceTaskState();
extern "C" void RefCallGesture();
extern "C" void RefCallGrficFromAlo();
extern "C" void RefCallHandsOff();
extern "C" void RefCallHideAloGlob();
extern "C" void RefCallHideBinoc();
extern "C" void RefCallHideBrief();
extern "C" void RefCallHideSwf();
extern "C" void RefCallHitFxRemove();
extern "C" void RefCallIncrementCounter();
extern "C" void RefCallIncrementCounterB();
extern "C" void RefCallInitStgSwitchPreStage();
extern "C" void RefCallJobBlotAddOptionalJob();
extern "C" void RefCallJobBlotAddRequiredJob();
extern "C" void RefCallJolt();
extern "C" void RefCallJoltCm();
extern "C" void RefCallJump();
extern "C" void RefCallLabel();
extern "C" void RefCallLift();
extern "C" void RefCallLockLeaseOfPlo();
extern "C" void RefCallPasegaApplyAseg();
extern "C" void RefCallPasegaEnsureAseg();
extern "C" void RefCallPasegaFindAlo();
extern "C" void RefCallPause();
extern "C" void RefCallPauseAmb();
extern "C" void RefCallPauseForever();
extern "C" void RefCallPhandleNewAloEmitter();
extern "C" void RefCallPhandleNewAloPart();
extern "C" void RefCallPhitfxSpawn();
extern "C" void RefCallPlayGuardScript();
extern "C" void RefCallPloLeaseCloneObject();
extern "C" void RefCallPosClosestOnCrv();
extern "C" void RefCallPrime();
extern "C" void RefCallPsaaFindAlo();
extern "C" void RefCallPsmaFindAlo();
extern "C" void RefCallQueueStream();
extern "C" void RefCallReach();
extern "C" void RefCallRemoveGeom();
extern "C" void RefCallRemoveObject();
extern "C" void RefCallRemovePhys();
extern "C" void RefCallRequestTaskState();
extern "C" void RefCallResetJob();
extern "C" void RefCallResetMurrayGoalStack();
extern "C" void RefCallRestartJob();
extern "C" void RefCallRetractAsega();
extern "C" void RefCallRetractGuardScript();
extern "C" void RefCallRetractMusic();
extern "C" void RefCallRevokeConfrontCamera();
extern "C" void RefCallRewindBlotLabel();
extern "C" void RefCallRtAloHide();
extern "C" void RefCallRtAloShow();
extern "C" void RefCallRumble();
extern "C" void RefCallSeek();
extern "C" void RefCallSeekAsega();
extern "C" void RefCallSeekBlotLabel();
extern "C" void RefCallSeekBlotLabelTime();
extern "C" void RefCallSendLoSpliceEvent5();
extern "C" void RefCallSendLoSpliceEvent6();
extern "C" void RefCallSendTaskTimeLimit();
extern "C" void RefCallSetActor();
extern "C" void RefCallSetAloInteract();
extern "C" void RefCallSetAloPartGrftak();
extern "C" void RefCallSetAloScrollingMasterSpeeds();
extern "C" void RefCallSetAloScrollingOffsets();
extern "C" void RefCallSetAmbRange();
extern "C" void RefCallSetAsegaPriority();
extern "C" void RefCallSetBlotLabelListFromRef();
extern "C" void RefCallSetClockSpeed();
extern "C" void RefCallSetContext();
extern "C" void RefCallSetDanceState();
extern "C" void RefCallSetEyes();
extern "C" void RefCallSetFocus();
extern "C" void RefCallSetGuardScriptCommand();
extern "C" void RefCallSetJobCompleteAseg();
extern "C" void RefCallSetJtAttach5();
extern "C" void RefCallSetJtAttach9();
extern "C" void RefCallSetJtAttachC_1424e0();
extern "C" void RefCallSetJtScriptGoal();
extern "C" void RefCallSetMurrayStateF();
extern "C" void RefCallSetPlayer();
extern "C" void RefCallSetResetFlag();
extern "C" void RefCallSetScrollerMasterSpeeds();
extern "C" void RefCallSetSlotSoSlot();
extern "C" void RefCallSetSmGoal();
extern "C" void RefCallSetSndbankMasterVolume();
extern "C" void RefCallSetSndbankVolumeFactor();
extern "C" void RefCallSetStgSwitchHitter();
extern "C" void RefCallSetStgSwitchStageHits();
extern "C" void RefCallSetTunnel();
extern "C" void RefCallShowAloGlob();
extern "C" void RefCallShowBinoc();
extern "C" void RefCallShowBrief();
extern "C" void RefCallShowSwf();
extern "C" void RefCallSignalSequence();
extern "C" void RefCallSlot290();
extern "C" void RefCallSlot298();
extern "C" void RefCallSlot2D0();
extern "C" void RefCallSnapAsega();
extern "C" void RefCallSoundEffect();
extern "C" void RefCallStartBlotLabel();
extern "C" void RefCallStartFade();
extern "C" void RefCallStartJsg();
extern "C" void RefCallStartJsgFocus();
extern "C" void RefCallStartJtCarry();
extern "C" void RefCallStartMurrayFlop();
extern "C" void RefCallStartMurrayLift();
extern "C" void RefCallStartMurrayThrow();
extern "C" void RefCallStartStream();
extern "C" void RefCallStartWipe();
extern "C" void RefCallStepStgSwitch();
extern "C" void RefCallStickGadgetObj();
extern "C" void RefCallStopAmb();
extern "C" void RefCallStopJsg();
extern "C" void RefCallStopSoundEffect();
extern "C" void RefCallStopStream();
extern "C" void RefCallSync();
extern "C" void RefCallTFindAsegLabel();
extern "C" void RefCallTakeOutBomb();
extern "C" void RefCallTimeToGoal();
extern "C" void RefCallToss();
extern "C" void RefCallUnhide();
extern "C" void RefCallUnlockLeaseOfPlo();
extern "C" void RefCallUnpause();
extern "C" void RefCallUntriggerSequence();
extern "C" void RefCallUseGuardAnimation();
extern "C" void RefCallUseGuardAnimationImmediate();
extern "C" void RefCallVirtual198();
extern "C" void RefCallVoice();
extern "C" void RefCallWait();
extern "C" void RefCallWaitForButton();
extern "C" void RefCallWaitForMusic();
extern "C" void RefCallWaitForVoice();
extern "C" void RefCallXfRefSetGoalEulerWorld();
extern "C" void RefCallXfRefSetGoalPointWorld();
extern "C" void RefCallXfRefSetGoalRange();
extern "C" void RefCallXfRefSetKind16Params();
extern "C" void RefChaser_SetStateAngleRanges();
extern "C" void RefChaser_SetStateAnim();
extern "C" void RefChaser_SetStateDistanceRanges();
extern "C" void RefClearHandsOff();
extern "C" void RefClearHudLabel();
extern "C" void RefDeliverJtLoot();
extern "C" void RefDropJtLoot();
extern "C" void RefEquipJtGadget();
extern "C" void RefForceTaskClosed();
extern "C" void RefForceTaskComplete();
extern "C" void RefGiveJtLoot();
extern "C" void RefGrab_FAddRsmg();
extern "C" void RefGrab_ReleasePlayer();
extern "C" void RefGrab_SetStateAnim();
extern "C" void RefGrab_Trigger();
extern "C" void RefIslotJtGadget();
extern "C" void RefJumpGuardScript();
extern "C" void RefPchzFriendlyFromWid();
extern "C" void RefPchzFriendlyFromWidOwner();
extern "C" void RefPgunFindVehicleGun();
extern "C" void RefPosAimAtPlayer();
extern "C" void RefPsmaApplySm();
extern "C" void RefReleaseJtLookHold();
extern "C" void RefResetRhythmScore();
extern "C" void RefSendGuardNoticeMessage();
extern "C" void RefSetHandsOff();
extern "C" void RefSetHubAllowedStates();
extern "C" void RefSetJtLookLimits();
extern "C" void RefSetJtLookTargetHeld();
extern "C" void RefSetJtPipeHandFoot();
extern "C" void RefSetJtRideOffset();
extern "C" void RefSetVehicleAmmo();
extern "C" void RefSetVehicleAmmoType();
extern "C" void RefShowHudLabel();
extern "C" void RefSpendVehicleGunAmmo();
extern "C" void RefStartKeypad();
extern "C" void RefSwarm_AddGroup();
extern "C" void RefSwitchCurrentTask();
extern "C" void RefUseStepguardDeathAnimation();
extern "C" void RefWarpStart();
extern "C" void RemoveSensorLo();
extern "C" void SelectCoinLootDef();
extern "C" void SelectLootDef();
extern "C" void SetAloAlpha();
extern "C" void SetAloFadeRate();
extern "C" void SetAloSelectedOid();
extern "C" void SetAmbPan();
extern "C" void SetAmbPitch();
extern "C" void SetAmbPos();
extern "C" void SetAmbVolume();
extern "C" void SetAsegaHandsOff();
extern "C" void SetAsegaMasterSpeed();
extern "C" void SetAsegaSpeed();
extern "C" void SetAsegsvtMaster();
extern "C" void SetButtonButtons();
extern "C" void SetCmFarClip();
extern "C" void SetCmFarFog();
extern "C" void SetCmFov();
extern "C" void SetCmMrdRatio();
extern "C" void SetCmNearFog();
extern "C" void SetCmRgbaFog__FP2CMP4RGBA();
extern "C" void SetCmUFogMax();
extern "C" void SetCrvRopeLength();
extern "C" void SetCrvRopeMode();
extern "C" void SetEmitterBlipmk();
extern "C" void SetEmitterEmitok();
extern "C" void SetEffectSpawnerLimit();
extern "C" void SetEmitterRipt();
extern "C" void SetEmitterUnpositioned();
extern "C" void SetEyesClosed__FP4EYESf();
extern "C" void SetJtHealth();
extern "C" void SetJtPower();
extern "C" void SetLightDynamic();
extern "C" void SetLightFExcludeDynamicObjects();
extern "C" void SetLightFallOff();
extern "C" void SetLightHighlightColor();
extern "C" void SetLightKind();
extern "C" void SetRhythmState();
extern "C" void SetSlotSoSmp();
extern "C" void SetSlotSoState();
extern "C" void SetSmaGoal__FP3SMA3OID();
extern "C" void SetSmaMask();
extern "C" void SetSmaSvt();
extern "C" void SetSoCnstrForce();
extern "C" void SetSoCnstrTorque();
extern "C" void SetSoDvGravity();
extern "C" void SetSoNoXpsAll();
extern "C" void SetStepGravityRatio__FP4STEPf();
extern "C" void SetStepRadTarget_thunk();
extern "C" void SetStepSpinRatio__FP4STEPf();
extern "C" void SetSuvSuvgk();
extern "C" void SetSuvSuvs();
extern "C" void SetSwFocusOverride();
extern "C" void SetSwFogHsv();
extern "C" void SetCameraZoneForcedState();
extern "C" void SetVehicleState();
extern "C" void SetVolbtnButtons();
extern "C" void SetOscillatorWavelength();
extern "C" void TStream();
extern "C" void Warp_SetState();
extern "C" void bevy_camera_cm_14f478();
extern "C" void bevy_camera_cm_14f630();
extern "C" void bevy_classes_c2cf880_105d58();
extern "C" void bevy_game_fields_104bf8();
extern "C" void bevy_game_methods_cls_10b028();
extern "C" void bevy_player_p15_binoc_active();
extern "C" void bevy_player_p4_144068();
extern "C" void RefCallSetLoPosMatFromLo();
extern "C" void RefCallAddLo();
extern "C" void RefCallRemoveLo();
extern "C" void func_00259AE8();
extern "C" void GetSoPathzone();
extern "C" void func_00100C80();
extern "C" void func_00101608();
extern "C" void RefCallAddProxySnd();
extern "C" void RefCallAddProxySlotSource();
extern "C" void RefCallSetAsegDefault();
extern "C" void func_00102538();
extern "C" void RefCallClearCameraZoneStep();
extern "C" void func_00102858();
extern "C" void func_00102C38();
extern "C" void func_00102D30();
extern "C" void func_00102E28();
extern "C" void func_00102F38();
extern "C" void func_00103048();
extern "C" void func_00103100();
extern "C" void func_001031B8();
extern "C" void func_00103270();
extern "C" void func_00103328();
extern "C" void func_001033E0();
extern "C" void RefCallAddGuardSensedObject();
extern "C" void RefCallAddGuardPriorityClass();
extern "C" void RefCallRemoveGuardPriorityClass();
extern "C" void func_00103630();
extern "C" void RefCallRemoveGuardSensedObject();
extern "C" void RefCallClearGuardSensing();
extern "C" void RefCallAddGuardIgnoredClass();
extern "C" void RefCallRemoveGuardIgnoredClass();
extern "C" void RefCallClearGuardIgnoredClasses();
extern "C" void RefCallAddGuardClassFilter();
extern "C" void RefCallRemoveGuardClassFilter();
extern "C" void RefCallClearGuardClassFilters();
extern "C" void RefCallFIsGuardInSgs();
extern "C" void RefCallSetGuardRefLists();
extern "C" void func_00103C18();
extern "C" void func_00103CA0();
extern "C" void func_00103D28();
extern "C" void func_00103DB0();
extern "C" void func_00103E38();
extern "C" void func_00103EC0();
extern "C" void RefCallSetGuardGotoTarget();
extern "C" void func_00103FE8();
extern "C" void RefCallSetGuardSensorLoState();
extern "C" void RefCallNNextSensorState();
extern "C" void RefCallSetSensorLoState();
extern "C" void func_00104350();
extern "C" void func_00104408();
extern "C" void func_001044B0();
extern "C" void func_00104558();
extern "C" void func_00104638();
extern "C" void RefCallFVolumeContainsPoint();
extern "C" void func_001049B0();
extern "C" void RefCallSetSmaGoalIfReachable();
extern "C" void RefCallSnapSmaToGoal();
extern "C" void RefCallDetonateBomb();
extern "C" void func_00104D70();
extern "C" void func_00104DF8();
extern "C" void func_00104E80();
extern "C" void RefCallAddButtonAseg();
extern "C" void func_00104FE8();
extern "C" void RefCallSetButtonRsmg();
extern "C" void func_00105158();
extern "C" void RefCallTriggerButton();
extern "C" void RefCallUntriggerButton();
extern "C" void func_001052F0();
extern "C" void func_00105398();
extern "C" void RefCallSetVolbtnRsmg();
extern "C" void func_00105508();
extern "C" void RefCallTriggerVolbtn();
extern "C" void RefCallUntriggerVolbtn();
extern "C" void func_001058F0();
extern "C" void func_00105978();
extern "C" void RefCallAddSwFocusFollower();
extern "C" void RefCallSendEmptyMessage();
extern "C" void func_00105CD0();
extern "C" void func_00105DE0();
extern "C" void func_00105E70();
extern "C" void func_00105F00();
extern "C" void func_00105F88();
extern "C" void RefCallAddScriptPause();
extern "C" void func_00106098();
extern "C" void func_001063A0();
extern "C" void func_00106448();
extern "C" void func_001064C0();
extern "C" void func_00106538();
extern "C" void func_001065E0();
extern "C" void func_00107728();
extern "C" void RefCallLaunchJtToTarget();
extern "C" void RefCallFCanJtThrowCarry();
extern "C" void func_0010AA90();
extern "C" void func_0010AB88();
extern "C" void RefCallSetJtCarryTarget();
extern "C" void RefCallPutDownJtCarry();
extern "C" void func_0010ADB8();
extern "C" void RefCallSetJtCarryLaunch();
extern "C" void func_0010B510();
extern "C" void func_0010B598();
extern "C" void func_0010B618();
extern "C" void func_0010B760();
extern "C" void func_0010B850();
extern "C" void func_0010B8F8();
extern "C" void func_0010B970();
extern "C" void RefCallAddBrkTouchClass();
extern "C" void RefCallSpawnAddRsmg();
extern "C" void RefCallSpawnAddTask();
extern "C" void RefCallFInvulnerable();
extern "C" void func_0010BD10();
extern "C" void func_0010BDC8();
extern "C" void func_0010BE70();
extern "C" void func_0010BEE8();
extern "C" void func_0010BF70();
extern "C" void RefCallSpawnSwHitFx();
extern "C" void func_0010C0A8();
extern "C" void func_0010C120();
extern "C" void func_0010C2E8();
extern "C" void func_0010CC70();
extern "C" void func_0010CD80();
extern "C" void func_0010CF18();
extern "C" void func_0010D028();
extern "C" void func_0010DAF0();
extern "C" void func_0010DB78();
extern "C" void func_00132ED0();
extern "C" void func_0013C4D8();
extern "C" void func_001443E8();
extern "C" void func_001443F8();
extern "C" void func_00144408();
extern "C" void AddButtonPushLo();
extern "C" void AddButtonPushClass();
extern "C" void AddVolbtnPushLo();
extern "C" void AddVolbtnPushClass();
extern "C" void SetCmEulerDegrees();
extern "C" void SetCmRadFovTarget();
extern "C" void MarkEffectSpawnerChanged();
extern "C" void SetEffectSpawnerTriggered();
extern "C" void func_001628B0();
extern "C" void func_00164098();
extern "C" void func_001732E0();
extern "C" void func_00173318();
extern "C" void func_00173358();
extern "C" void func_00173398();
extern "C" void Chaser_SetTurnSmp();
extern "C" void Chaser_SetSpeedGain();
extern "C" void func_00184028();
extern "C" void func_00184040();
extern "C" void SetLightStrength();
extern "C" void SetLightCone();
extern "C" void func_001A6260();
extern "C" void SetLoEulerDegrees();
extern "C" void func_001A6C90();
extern "C" void SetAloFreezeMode();
extern "C" void func_001A6E38();
extern "C" void func_001A6E70();
extern "C" void AddStgActionSelectObject();
extern "C" void AddStgActionExplodeObject();
extern "C" void AddStgActionSpliceEvent();
extern "C" void func_001BEAA8();
extern "C" void RtAlo_AddLight();
extern "C" void AddPzlinkTarget();
extern "C" void AddPzlinkTargetPos();
extern "C" void func_001C3C08();
extern "C" void FPoHasVjoyMode();
extern "C" void SetPoCameraTn();
extern "C" void IdCoinLootDef();
extern "C" void func_001C7B10();
extern "C" void RefClonePoolLeasedObjects();
extern "C" void AddLaserFilterCid();
extern "C" void AddLaserFilterOid();
extern "C" void func_001E0128();
extern "C" void func_001E0158();
extern "C" void func_001E01C8();
extern "C" void SetCrvRopeStart();
extern "C" void SetCrvRopeEnd();
extern "C" void SEndCrvAttachment();
extern "C" void GetCrvRopeMode();
extern "C" void OidSmaState();
extern "C" void RefGuardQueuedActions();
extern "C" void SetSoSShadow();
extern "C" void func_001F2718();
extern "C" void func_001F2740();
extern "C" void func_001F2758();
extern "C" void func_001F2768();
extern "C" void GetSoVelocityLocal();
extern "C" void GetSoAngularVelocityLocal();
extern "C" void SetSoVelocityLocal();
extern "C" void SetSoAngularVelocityLocal();
extern "C" void SetSoIntersectionFlag();
extern "C" void func_001F6960();
extern "C" void SetSoImpactKind();
extern "C" void GetSoImpactKind();
extern "C" void func_001F7B58();
extern "C" void func_001F7B68();
extern "C" void func_001F7B78();
extern "C" void func_001F7B88();
extern "C" void func_001F7B98();
extern "C" void func_001F7BF0();
extern "C" void SetSoSphereKind();
extern "C" void func_001F7EF0();
extern "C" void func_001F7F08();
extern "C" void SetSoNoSafePoint();
extern "C" void func_001F7F48();
extern "C" void func_001F83B0();
extern "C" void func_001F83E0();
extern "C" void func_001F8410();
extern "C" void func_001F8440();
extern "C" void func_001F8470();
extern "C" void func_001F84A0();
extern "C" void func_001F84D0();
extern "C" void func_001F8500();
extern "C" void SetAloRenderedHierarchy();
extern "C" void GetXfRefLimitLo();
extern "C" void SetXfRefLimitLo();
extern "C" void GetXfRefLimitHi();
extern "C" void SetXfRefLimitHi();
extern "C" void func_001F8870();
extern "C" void func_001F8898();
extern "C" void XfRef_Wake();
extern "C" void func_00203FA0();
extern "C" void GetGuardSensor();
extern "C" void func_00206458();
extern "C" void func_00206488();
extern "C" void func_002064A0();
extern "C" void func_002064C0();
extern "C" void SetGuardCurrentTarget();
extern "C" void RefGuardSgsList();
extern "C" void func_0020A518();
extern "C" void SetGuardIdleVariant();
extern "C" void PloEnsureGuardAimObject();
extern "C" void func_0020AF08();
extern "C" void SetSwFogOpacity();
extern "C" void SetSwFogBrightness();
extern "C" void func_00210978();
extern "C" void SelectCameraZoneStep();
extern "C" void GetTnStepCid();
extern "C" void PtnfnFromTn();
extern "C" void SetTnOffsetScale();
extern "C" void GetTnOffsetScale();
extern "C" void func_00226370();
extern "C" void GetWarpIrow();
extern "C" void GetCmPos();
extern "C" void PmatCm();
extern "C" void func_002562B8();
extern "C" void func_002562E0();
extern "C" void func_002562F0();
extern "C" void func_00256318();
extern "C" void func_00256328();
extern "C" void func_00256350();
extern "C" void GetJtHealth();
extern "C" void SetEmitterEmitpk();
extern "C" void GetEmitterEmitpk();
extern "C" void GetEmitterEmitok();
extern "C" void PemitpointEnsureEmitter();
extern "C" void PemitboxEnsureEmitter();
extern "C" void PemitcurveEnsureEmitter();
extern "C" void PvEmitripEnsureEmitterRipt2();
extern "C" void PvEmitripEnsureEmitterRipt3();
extern "C" void PvEmitripEnsureEmitterRipt8();
extern "C" void PvEmitblipEnsureEmitterBlipmk2();
extern "C" void PvEmitblipEnsureEmitterBlipmk1();
extern "C" void PemitbEnsureSuv();
extern "C" void PemitblipEnsureSuv();
extern "C" void PemitripEnsureSuv();
extern "C" void GetSuvEmitpk();
extern "C" void GetSuvEmitok();
extern "C" void PemitpointEnsureSuv();
extern "C" void PemitboxEnsureSuv();
extern "C" void PemitcurveEnsureSuv();
extern "C" void SetSuvRipt();
extern "C" void GetSuvRipt();
extern "C" void PvEmitripEnsureSuvRipt2();
extern "C" void PvEmitripEnsureSuvRipt3();
extern "C" void PvEmitripEnsureSuvRipt8();
extern "C" void SetSuvBlipmk();
extern "C" void GetSuvBlipmk();
extern "C" void PvEmitblipEnsureSuvBlipmk2();
extern "C" void PvEmitblipEnsureSuvBlipmk1();
extern "C" void PmemberAttachCrv();
extern "C" void PmemberAttachCyl();
extern "C" void PmemberAttachFlat();
extern "C" void PmemberHbsk();
extern "C" void PmemberAttachPt();
extern "C" void PmemberAttachZone();
extern "C" void PmemberHnd();
extern "C" void PmemberPipe();
extern "C" void PmemberCrv13();
extern "C" void func_00259C10();
extern "C" void SetGuardSensorVolume();
extern "C" void func_00259D48();
extern "C" void func_00259D70();
extern char forward_D_002B0000[] asm("D_002B0000");

extern "C" void SetCmPos();
extern "C" void SetCmMatOption();
extern "C" void GetGuardSensorVolume();

#ifdef __mips__
// data-ok: retail's bytes at 0X2AC880
void *D_002AC880[10] = {(void *)7, (void *)4, (void *)0xffff0000, (void *)CidGetBasic, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC8A8
void *D_002AC8A8[10] = {(void *)0x2000, (void *)4, (void *)0xffff0000, (void *)func_00132ED0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC8D0
void *D_002AC8D0[10] = {0, (void *)1, 0, 0, (void *)RefCallFIsBasicDerivedFrom, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC8F8
void *D_002AC8F8[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionBool, 0, (void *)RefCallEnsureOptionBool, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC920
void *D_002AC920[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionInt, 0, (void *)RefCallEnsureOptionInt, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC948
void *D_002AC948[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionFloat, 0, (void *)RefCallEnsureOptionFloat, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC970
void *D_002AC970[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionClq, 0, (void *)RefCallEnsureOptionClq, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC998
void *D_002AC998[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionLm, 0, (void *)RefCallEnsureOptionLm, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC9C0
void *D_002AC9C0[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionInt_132d88, 0, (void *)RefCallEnsureOptionInt_132d88, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AC9E8
void *D_002AC9E8[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionVector, 0, (void *)RefCallEnsureOptionVector, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACA10
void *D_002ACA10[10] = {(void *)18, (void *)0x401, (void *)RefCallEnsureOptionBasicNull, 0, (void *)RefCallEnsureOptionBasicNull, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACA38
void *D_002ACA38[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSendLoSpliceEvent5, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACA60
void *D_002ACA60[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSendLoSpliceEvent6, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACA88
void *D_002ACA88[10] = {(void *)1, (void *)0x122, (void *)56, 0, (void *)forward_D_002B0000, (void *)12, (void *)forward_D_002B0000, (void *)12, 0, 0};

// data-ok: retail's bytes at 0X2ACAB0
void *D_002ACAB0[10] = {(void *)0x1008, (void *)0x124, (void *)0xffff0000, (void *)func_001A6C90, (void *)0xffff0000, (void *)SetAloFreezeMode, (void *)0xffff0000, (void *)SetAloFreezeMode, 0, 0};

// data-ok: retail's bytes at 0X2ACAD8
unsigned int D_002ACAD8[10] = {6, 2, 24, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACB00
void *D_002ACB00[10] = {(void *)6, (void *)4, (void *)0xffff0000, (void *)func_001A6260, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACB28
void *D_002ACB28[10] = {0, (void *)1, 0, 0, (void *)RefCallFLoHasOid, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACB50
void *D_002ACB50[10] = {(void *)0x2006, (void *)4, (void *)0xffff0000, (void *)PpoolFromLoClone, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACB78
struct {
    char m0[4];
    unsigned int m1[9];
} D_002ACB78 = {
    "0 ",
    {2, 16, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2ACBA0
void *D_002ACBA0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallAttachLo, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACBC8
void *D_002ACBC8[10] = {(void *)2, (void *)36, (void *)0xffff0000, (void *)PosLoWorld, (void *)0x1e0000, (void *)12, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACBF0
void *D_002ACBF0[10] = {(void *)4, (void *)36, (void *)0xffff0000, (void *)PmatLoWorld, (void *)0x1f0000, (void *)12, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACC18
void *D_002ACC18[10] = {(void *)2, (void *)36, (void *)0xffff0000, (void *)GetLoEulerDegrees, (void *)0xffff0000, (void *)SetLoEulerDegrees, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACC40
void *D_002ACC40[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetLoPosMatFromLo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACC68
void *D_002ACC68[10] = {(void *)18, (void *)0x4401, (void *)RefCallAddLo, 0, (void *)RefCallAddLo, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACC90
void *D_002ACC90[10] = {(void *)18, (void *)0x4401, (void *)RefCallDeferLoRemove, 0, (void *)RefCallRemoveLo, 0, 0, 0, 0, 0};

// data-ok: typed from the table at 0x2ACC90 (a descriptor: kind, flags, handler; func_00259AE8 is the leaf at the end of func_00259AC8), retail's bytes at 0X2ACCB8
void *D_002ACCB8[10] = {0, (void *)4, (void *)0xffff0000, (void *)func_00259AE8, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACCE0
unsigned int D_002ACCE0[10] = {6, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACD08
unsigned int D_002ACD08[10] = {2, 0x124, 0x220000, 12, 0x240000, 12, 0x240000, 12, 0, 0};

// data-ok: retail's bytes at 0X2ACD30
unsigned int D_002ACD30[10] = {2, 0x124, 0x230000, 12, 0x250000, 12, 0x250000, 12, 0, 0};

// data-ok: retail's bytes at 0X2ACD58
unsigned int D_002ACD58[10] = {5, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACD80
void *D_002ACD80[10] = {0, (void *)0x104, (void *)0xffff0000, (void *)func_001A6E70, 0, 0, (void *)0xffff0000, (void *)func_001A6E38, 0, 0};

// data-ok: retail's bytes at 0X2ACDA8
void *D_002ACDA8[10] = {(void *)0x1001, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)SetSoCnstrForce, (void *)0xffff0000, (void *)SetSoCnstrForce, 0, 0};

// data-ok: retail's bytes at 0X2ACDD0
void *D_002ACDD0[10] = {(void *)0x1001, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)SetSoCnstrTorque, (void *)0xffff0000, (void *)SetSoCnstrTorque, 0, 0};

// data-ok: retail's bytes at 0X2ACDF8
void *D_002ACDF8[10] = {(void *)2, (void *)0x124, (void *)0xffff0000, (void *)GetSoDvGravity, (void *)0xffff0000, (void *)SetSoDvGravity, (void *)0xffff0000, (void *)SetSoDvGravity, 0, 0};

// data-ok: retail's bytes at 0X2ACE20
void *D_002ACE20[10] = {(void *)1, (void *)162, (void *)0x13c, 0, (void *)0xffff0000, (void *)SetSoSShadow, (void *)0x13c, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACE48
void *D_002ACE48[10] = {0, (void *)0x124, (void *)0xffff0000, (void *)func_001F6960, (void *)0xffff0000, (void *)SetSoIntersectionFlag, (void *)0xffff0000, (void *)SetSoIntersectionFlag, 0, 0};

// data-ok: retail's bytes at 0X2ACE70
void *D_002ACE70[10] = {0, (void *)36, (void *)0xffff0000, (void *)GetSoNoXpsAll, (void *)0xffff0000, (void *)SetSoNoXpsAll, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACE98
void *D_002ACE98[10] = {0, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)func_001F7F48, (void *)0xffff0000, (void *)func_001F7F48, 0, 0};

// data-ok: retail's bytes at 0X2ACEC0
void *D_002ACEC0[10] = {0, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)SetAloRenderedHierarchy, 0, 0};

// data-ok: retail's bytes at 0X2ACEE8
void *D_002ACEE8[10] = {(void *)6, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)SetAloSelectedOid, (void *)0xffff0000, (void *)SetAloSelectedOid, 0, 0};

// data-ok: retail's bytes at 0X2ACF10
void *D_002ACF10[10] = {(void *)18, (void *)0x401, (void *)RefCallClearAloSelectedOid, 0, (void *)RefCallClearAloSelectedOid, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACF38
void *D_002ACF38[10] = {0, (void *)1, 0, 0, (void *)func_00100C80, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACF60
void *D_002ACF60[10] = {(void *)18, (void *)0x401, (void *)RefCallShowAloGlob, 0, (void *)RefCallShowAloGlob, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACF88
void *D_002ACF88[10] = {(void *)18, (void *)0x401, (void *)RefCallHideAloGlob, 0, (void *)RefCallHideAloGlob, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACFB0
void *D_002ACFB0[10] = {(void *)18, (void *)0x401, (void *)RefCallEnableAloPart, 0, (void *)RefCallEnableAloPart, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ACFD8
void *D_002ACFD8[10] = {(void *)18, (void *)0x401, (void *)RefCallDisableAloPart, 0, (void *)RefCallDisableAloPart, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD000
void *D_002AD000[10] = {(void *)18, (void *)0x401, (void *)RefCallSetAloPartGrftak, 0, (void *)RefCallSetAloPartGrftak, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD028
void *D_002AD028[10] = {(void *)0x1011, (void *)0x2092, (void *)232, 0, (void *)232, 0, (void *)232, 0, (void *)0xffff0000, (void *)func_001F7B98};

// data-ok: retail's bytes at 0X2AD050
void *D_002AD050[10] = {(void *)1, (void *)0x2092, (void *)236, 0, (void *)236, 0, (void *)236, 0, (void *)0xffff0000, (void *)func_001F7B98};

// data-ok: retail's bytes at 0X2AD078
void *D_002AD078[10] = {0, (void *)0x2092, (void *)240, 0, (void *)240, 0, (void *)240, 0, (void *)0xffff0000, (void *)func_001F7B98};

// data-ok: retail's bytes at 0X2AD0A0
void *D_002AD0A0[10] = {0, (void *)0x124, (void *)0xffff0000, (void *)func_001F8500, (void *)0xffff0000, (void *)func_001F84D0, (void *)0xffff0000, (void *)func_001F84D0, 0, 0};

// data-ok: retail's bytes at 0X2AD0C8
void *D_002AD0C8[10] = {(void *)18, (void *)0x401, (void *)RefCallSetAloInteract, 0, (void *)RefCallSetAloInteract, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD0F0
void *D_002AD0F0[10] = {(void *)5, (void *)1, 0, 0, (void *)RefCallGrficFromAlo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD118
void *D_002AD118[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallFadeAloOut, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD140
void *D_002AD140[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallFadeAloIn, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD168
void *D_002AD168[10] = {(void *)1, (void *)0x122, (void *)0x12c, 0, (void *)0xffff0000, (void *)SetAloAlpha, (void *)0xffff0000, (void *)SetAloAlpha, 0, 0};

// data-ok: retail's bytes at 0X2AD190
void *D_002AD190[10] = {(void *)1, (void *)0x122, (void *)0x130, 0, (void *)0xffff0000, (void *)SetAloFadeRate, (void *)0xffff0000, (void *)SetAloFadeRate, 0, 0};

// data-ok: retail's bytes at 0X2AD1B8
void *D_002AD1B8[10] = {(void *)1, (void *)0x2092, (void *)212, 0, (void *)212, 0, (void *)212, 0, (void *)0xffff0000, (void *)func_001F7BF0};

// data-ok: retail's bytes at 0X2AD1E0
void *D_002AD1E0[10] = {(void *)1, (void *)0x2092, (void *)216, 0, (void *)216, 0, (void *)216, 0, (void *)0xffff0000, (void *)func_001F7BF0};

// data-ok: retail's bytes at 0X2AD208
void *D_002AD208[10] = {(void *)0x1032, (void *)0x124, (void *)0xffff0000, (void *)func_001F7EF0, (void *)0xffff0000, (void *)SetSoSphereKind, (void *)0xffff0000, (void *)SetSoSphereKind, 0, 0};

// data-ok: retail's bytes at 0X2AD230
void *D_002AD230[10] = {(void *)0x103d, (void *)0x104, (void *)0xffff0000, (void *)func_001F2740, 0, 0, (void *)0xffff0000, (void *)func_001F2718, 0, 0};

// data-ok: retail's bytes at 0X2AD258
void *D_002AD258[10] = {0, (void *)0x124, (void *)0xffff0000, (void *)func_001F7F08, (void *)0xffff0000, (void *)SetSoNoSafePoint, (void *)0xffff0000, (void *)SetSoNoSafePoint, 0, 0};

// data-ok: retail's bytes at 0X2AD280
void *D_002AD280[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetAloScrollingMasterSpeeds, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD2A8
void *D_002AD2A8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetAloScrollingOffsets, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD2D0
void *D_002AD2D0[10] = {(void *)0x208a, (void *)1, 0, 0, (void *)RefCallPsaaFindAlo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD2F8
unsigned int D_002AD2F8[10] = {1, 146, 160, 0, 160, 0, 160, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD320
unsigned int D_002AD320[10] = {2, 146, 144, 0, 144, 0, 144, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD348
void *D_002AD348[10] = {0, (void *)0x124, (void *)0xffff0000, (void *)func_001F2758, (void *)0xffff0000, (void *)func_001F2768, (void *)0xffff0000, (void *)func_001F2768, 0, 0};

// data-ok: retail's bytes at 0X2AD370
void *D_002AD370[10] = {(void *)0x1040, (void *)0x124, (void *)0xffff0000, (void *)GetSoImpactKind, (void *)0xffff0000, (void *)SetSoImpactKind, (void *)0xffff0000, (void *)SetSoImpactKind, 0, 0};

// data-ok: retail's bytes at 0X2AD398
void *D_002AD398[10] = {(void *)5, (void *)0x124, (void *)0xffff0000, (void *)func_001F7B68, (void *)0xffff0000, (void *)func_001F7B58, (void *)0xffff0000, (void *)func_001F7B58, 0, 0};

// data-ok: retail's bytes at 0X2AD3C0
void *D_002AD3C0[10] = {(void *)5, (void *)0x124, (void *)0xffff0000, (void *)func_001F7B88, (void *)0xffff0000, (void *)func_001F7B78, (void *)0xffff0000, (void *)func_001F7B78, 0, 0};

// data-ok: retail's bytes at 0X2AD3E8
void *D_002AD3E8[10] = {(void *)0x2086, (void *)1, 0, 0, (void *)RefCallPasegaFindAlo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD410
void *D_002AD410[10] = {(void *)0x2088, (void *)1, 0, 0, (void *)RefCallPsmaFindAlo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD438
void *D_002AD438[10] = {(void *)2, (void *)0x124, (void *)0xffff0000, (void *)GetSoVelocityLocal, (void *)0xffff0000, (void *)SetSoVelocityLocal, (void *)0xffff0000, (void *)SetSoVelocityLocal, 0, 0};

// data-ok: retail's bytes at 0X2AD460
void *D_002AD460[10] = {(void *)2, (void *)0x124, (void *)0xffff0000, (void *)GetSoAngularVelocityLocal, (void *)0xffff0000, (void *)SetSoAngularVelocityLocal, (void *)0xffff0000, (void *)SetSoAngularVelocityLocal, 0, 0};

// data-ok: retail's bytes at 0X2AD488
void *D_002AD488[10] = {(void *)0x2095, (void *)1, 0, 0, (void *)RefCallPhandleNewAloEmitter, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD4B0
void *D_002AD4B0[10] = {(void *)0x2096, (void *)1, 0, 0, (void *)RefCallPhandleNewAloPart, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD4D8
void *D_002AD4D8[10] = {(void *)18, (void *)0x401, (void *)func_00101608, 0, (void *)func_00101608, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD500
void *D_002AD500[10] = {(void *)1, (void *)0x124, (void *)0xffff0000, (void *)func_001F83E0, (void *)0xffff0000, (void *)func_001F83B0, (void *)0xffff0000, (void *)func_001F83B0, 0, 0};

// data-ok: retail's bytes at 0X2AD528
void *D_002AD528[10] = {(void *)1, (void *)0x124, (void *)0xffff0000, (void *)func_001F8440, (void *)0xffff0000, (void *)func_001F8410, (void *)0xffff0000, (void *)func_001F8410, 0, 0};

// data-ok: retail's bytes at 0X2AD550
void *D_002AD550[10] = {(void *)1, (void *)0x124, (void *)0xffff0000, (void *)func_001F84A0, (void *)0xffff0000, (void *)func_001F8470, (void *)0xffff0000, (void *)func_001F8470, 0, 0};

// data-ok: typed from the table at 0x2ACC90 (a descriptor: kind, flags, handler), retail's bytes at 0X2AD578
void *D_002AD578[10] = {(void *)0x2011, (void *)4, (void *)0xffff0000, (void *)GetSoPathzone, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD5A0
unsigned int D_002AD5A0[10] = {1, 4, 0xa0000, 12, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD5C8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD5C8 = {
    "\012",
    {18, 80, 0, 80, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD5F0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD5F0 = {
    "\012",
    {18, 88, 0, 88, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD618
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD618 = {
    "\012",
    {18, 80, 0, 80, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD640
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD640 = {
    "\012",
    {18, 88, 0, 88, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD668
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD668 = {
    "\012",
    {18, 80, 0, 80, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD690
unsigned int D_002AD690[10] = {1, 18, 80, 0, 80, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD6B8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD6B8 = {
    "\012",
    {18, 84, 0, 84, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD6E0
unsigned int D_002AD6E0[10] = {1, 18, 92, 0, 92, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD708
void *D_002AD708[10] = {(void *)1, (void *)34, (void *)120, 0, (void *)0xffff0000, (void *)SetEyesClosed__FP4EYESf, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD730
void *D_002AD730[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetScrollerMasterSpeeds, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD758
unsigned int D_002AD758[10] = {1, 18, 80, 0, 80, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD780
unsigned int D_002AD780[10] = {1, 18, 84, 0, 84, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD7A8
unsigned int D_002AD7A8[10] = {1, 18, 88, 0, 88, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD7D0
unsigned int D_002AD7D0[10] = {1, 18, 92, 0, 92, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD7F8
void *D_002AD7F8[10] = {(void *)18, (void *)0x400, (void *)RefCallAddProxySnd, 0, 0, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD820
void *D_002AD820[10] = {(void *)18, (void *)0x400, (void *)RefCallAddProxySlotSource, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD848
void *D_002AD848[10] = {(void *)14, (void *)0x2080, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)Proxy_PsndDefault};

// data-ok: retail's bytes at 0X2AD870
void *D_002AD870[10] = {(void *)1, (void *)0x2080, 0, 0, 0, 0, (void *)4, 0, (void *)0xffff0000, (void *)Proxy_PsndDefault};

// data-ok: retail's bytes at 0X2AD898
void *D_002AD898[10] = {(void *)1, (void *)0x2080, 0, 0, 0, 0, (void *)8, 0, (void *)0xffff0000, (void *)Proxy_PsndDefault};

// data-ok: retail's bytes at 0X2AD8C0
void *D_002AD8C0[10] = {(void *)1, (void *)0x2080, 0, 0, 0, 0, (void *)12, 0, (void *)0xffff0000, (void *)Proxy_PsndDefault};

// data-ok: retail's bytes at 0X2AD8E8
void *D_002AD8E8[10] = {(void *)1, (void *)0x2080, 0, 0, 0, 0, (void *)16, 0, (void *)0xffff0000, (void *)Proxy_PsndDefault};

// data-ok: retail's bytes at 0X2AD910
void *D_002AD910[10] = {(void *)0x2086, (void *)1, 0, 0, (void *)RefCallPasegaApplyAseg, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD938
void *D_002AD938[10] = {(void *)18, (void *)0x400, (void *)RefCallSetAsegDefault, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD960
void *D_002AD960[10] = {(void *)0x2086, (void *)1, 0, 0, (void *)RefCallPasegaEnsureAseg, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD988
void *D_002AD988[10] = {(void *)1, (void *)162, (void *)120, 0, (void *)0xffff0000, (void *)SetAsegsvtMaster, (void *)120, 0, 0, 0};

// data-ok: retail's bytes at 0X2AD9B0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD9B0 = {
    "\011",
    {130, 128, 0, 0, 0, 128, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AD9D8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AD9D8 = {
    "\012",
    {130, 144, 0, 0, 0, 144, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2ADA00
unsigned int D_002ADA00[10] = {5, 146, 108, 0, 108, 0, 108, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADA28
unsigned int D_002ADA28[10] = {0, 146, 112, 0, 112, 0, 112, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADA50
unsigned int D_002ADA50[10] = {1, 2, 116, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADA78
void *D_002ADA78[10] = {(void *)1, (void *)1, 0, 0, (void *)RefCallTFindAsegLabel, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADAA0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002ADAA0 = {
    "m ",
    {2, 20, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2ADAC8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002ADAC8 = {
    "0 ",
    {2, 24, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2ADAF0
unsigned int D_002ADAF0[10] = {1, 2, 28, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADB18
void *D_002ADB18[10] = {(void *)1, (void *)34, (void *)68, 0, (void *)0xffff0000, (void *)SetAsegaSpeed, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADB40
void *D_002ADB40[10] = {(void *)1, (void *)34, (void *)72, 0, (void *)0xffff0000, (void *)SetAsegaMasterSpeed, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADB68
void *D_002ADB68[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetAsegaPriority, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADB90
void *D_002ADB90[10] = {0, (void *)34, (void *)88, 0, (void *)0xffff0000, (void *)SetAsegaHandsOff, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADBB8
void *D_002ADBB8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSeekAsega, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADBE0
void *D_002ADBE0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallRetractAsega, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADC08
void *D_002ADC08[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSnapAsega, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADC30
void *D_002ADC30[10] = {0, (void *)4, (void *)0xffff0000, (void *)FAsegaGone, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADC58
void *D_002ADC58[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallPauseAmb, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADC80
void *D_002ADC80[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallContinueAmb, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADCA8
void *D_002ADCA8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStopAmb, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADCD0
void *D_002ADCD0[10] = {(void *)1, (void *)34, (void *)16, 0, (void *)0xffff0000, (void *)SetAmbVolume, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADCF8
void *D_002ADCF8[10] = {(void *)5, (void *)34, (void *)20, 0, (void *)0xffff0000, (void *)SetAmbPan, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADD20
void *D_002ADD20[10] = {(void *)1, (void *)34, (void *)24, 0, (void *)0xffff0000, (void *)SetAmbPitch, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADD48
void *D_002ADD48[10] = {(void *)0x2002, (void *)34, (void *)28, 0, (void *)0xffff0000, (void *)SetEmitterUnpositioned, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADD70
void *D_002ADD70[10] = {(void *)2, (void *)34, (void *)32, 0, (void *)0xffff0000, (void *)SetAmbPos, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADD98
void *D_002ADD98[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetAmbRange, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADDC0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002ADDC0 = {
    "\012",
    {2, 48, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2ADDE8
void *D_002ADDE8[10] = {(void *)0x2097, (void *)1, 0, 0, (void *)RefCallStartStream, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADE10
void *D_002ADE10[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStopStream, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADE38
void *D_002ADE38[10] = {0, (void *)1, 0, 0, (void *)RefCallFStreamPlaying, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADE60
void *D_002ADE60[10] = {(void *)1, (void *)4, (void *)0xffff0000, (void *)TStream, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADE88
void *D_002ADE88[10] = {(void *)1, (void *)1, 0, 0, (void *)RefCallDtStream, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADEB0
void *D_002ADEB0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallIncrementCounter, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADED8
void *D_002ADED8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallDecrementCounter, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADF00
void *D_002ADF00[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallIncrementCounterB, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADF28
void *D_002ADF28[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallDecrementCounterB, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADF50
void *D_002ADF50[10] = {(void *)0x2097, (void *)1, 0, 0, (void *)RefCallQueueStream, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADF78
void *D_002ADF78[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallDequeueStream, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADFA0
void *D_002ADFA0[10] = {(void *)1, (void *)1, 0, 0, (void *)func_00102538, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADFC8
void *D_002ADFC8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetSndbankMasterVolume, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2ADFF0
void *D_002ADFF0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetSndbankVolumeFactor, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE018
void *D_002AE018[10] = {(void *)0x1007, (void *)0x122, (void *)224, 0, (void *)0xffff0000, (void *)SetLightKind, (void *)0xffff0000, (void *)SetLightKind, 0, 0};

// data-ok: retail's bytes at 0X2AE040
void *D_002AE040[10] = {(void *)2, (void *)162, (void *)240, 0, (void *)0xffff0000, (void *)SetLightHighlightColor, (void *)240, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE068
void *D_002AE068[10] = {(void *)1, (void *)162, (void *)0x150, 0, (void *)0xffff0000, (void *)SetLightStrength, (void *)0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE090
void *D_002AE090[10] = {(void *)1, (void *)162, (void *)0x154, 0, (void *)0xffff0000, (void *)SetLightCone, (void *)0x154, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE0B8
struct {
    char m0[4];
    void *m1[9];
} D_002AE0B8 = {
    "\012",
    {(void *)162, (void *)0x164, 0, (void *)0xffff0000, (void *)SetLightFallOff, (void *)0x164, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AE0E0
unsigned int D_002AE0E0[10] = {0, 146, 0x158, 0, 0x158, 0, 0x158, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE108
void *D_002AE108[10] = {0, (void *)162, (void *)0x15c, 0, (void *)0xffff0000, (void *)SetLightFExcludeDynamicObjects, (void *)0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE130
void *D_002AE130[10] = {0, (void *)162, (void *)0x160, 0, (void *)0xffff0000, (void *)SetLightDynamic, (void *)0x160, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE158
void *D_002AE158[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallJoltCm, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE180
void *D_002AE180[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallSetResetFlag, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE1A8
void *D_002AE1A8[10] = {(void *)1, (void *)0x122, (void *)32, 0, (void *)0xffff0000, (void *)SetCmFov, (void *)0xffff0000, (void *)SetCmFov, 0, 0};

// data-ok: retail's bytes at 0X2AE1D0
void *D_002AE1D0[10] = {(void *)1, (void *)0x122, (void *)36, 0, (void *)0xffff0000, (void *)SetCmRadFovTarget, (void *)0xffff0000, (void *)SetCmRadFovTarget, 0, 0};

// data-ok: retail's bytes at 0X2AE1F8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AE1F8 = {
    "\014",
    {146, 44, 0, 44, 0, 44, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AE220
void *D_002AE220[10] = {(void *)1, (void *)0x122, (void *)76, 0, (void *)0xffff0000, (void *)bevy_camera_cm_14f630, (void *)0xffff0000, (void *)bevy_camera_cm_14f630, 0, 0};

// data-ok: retail's bytes at 0X2AE248
void *D_002AE248[10] = {(void *)1, (void *)0x122, (void *)80, 0, (void *)0xffff0000, (void *)SetCmFarClip, (void *)0xffff0000, (void *)SetCmFarClip, 0, 0};

// data-ok: retail's bytes at 0X2AE270
void *D_002AE270[10] = {(void *)1, (void *)0x122, (void *)0x240, 0, (void *)0xffff0000, (void *)SetCmNearFog, (void *)0xffff0000, (void *)SetCmNearFog, 0, 0};

// data-ok: retail's bytes at 0X2AE298
void *D_002AE298[10] = {(void *)1, (void *)0x122, (void *)0x244, 0, (void *)0xffff0000, (void *)SetCmFarFog, (void *)0xffff0000, (void *)SetCmFarFog, 0, 0};

// data-ok: retail's bytes at 0X2AE2C0
struct {
    char m0[4];
    void *m1[9];
} D_002AE2C0 = {
    "\015",
    {(void *)162, (void *)0x24c, 0, (void *)0xffff0000, (void *)SetCmRgbaFog__FP2CMP4RGBA, (void *)0x24c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AE2E8
void *D_002AE2E8[10] = {(void *)1, (void *)0x122, (void *)0x248, 0, (void *)0xffff0000, (void *)SetCmUFogMax, (void *)0xffff0000, (void *)SetCmUFogMax, 0, 0};

// data-ok: retail's bytes at 0X2AE310
void *D_002AE310[10] = {(void *)1, (void *)0x122, (void *)24, 0, (void *)0xffff0000, (void *)SetCmMrdRatio, (void *)0xffff0000, (void *)SetCmMrdRatio, 0, 0};

// data-ok: retail's bytes at 0X2AE338
void *D_002AE338[10] = {(void *)2, (void *)36, (void *)0xffff0000, (void *)GetCmPos, (void *)0xffff0000, (void *)SetCmPos, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE360
void *D_002AE360[10] = {(void *)4, (void *)36, (void *)0xffff0000, (void *)PmatCm, (void *)0xffff0000, (void *)SetCmMatOption, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE388
void *D_002AE388[10] = {(void *)2, (void *)36, (void *)0xffff0000, (void *)bevy_camera_cm_14f478, (void *)0xffff0000, (void *)SetCmEulerDegrees, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE3B0
unsigned int D_002AE3B0[10] = {1, 146, 0x620, 0, 0x624, 0, 0x624, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE3D8
unsigned int D_002AE3D8[10] = {5, 146, 228, 0, 228, 0, 228, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE400
void *D_002AE400[10] = {(void *)7, (void *)0x124, (void *)0xffff0000, (void *)GetTnStepCid, (void *)0xffff0000, (void *)SelectCameraZoneStep, (void *)0xffff0000, (void *)SelectCameraZoneStep, 0, 0};

// data-ok: retail's bytes at 0X2AE428
void *D_002AE428[10] = {(void *)18, (void *)0x400, (void *)RefCallClearCameraZoneStep, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE450
void *D_002AE450[10] = {(void *)1, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE478
struct {
    char m0[4];
    void *m1[9];
} D_002AE478 = {
    "\011",
    {(void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE4A0
struct {
    char m0[4];
    void *m1[9];
} D_002AE4A0 = {
    "\012",
    {(void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE4C8
struct {
    char m0[4];
    void *m1[9];
} D_002AE4C8 = {
    "\011",
    {(void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE4F0
struct {
    char m0[4];
    void *m1[9];
} D_002AE4F0 = {
    "\012",
    {(void *)0x2092, (void *)72, 0, (void *)72, 0, (void *)72, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE518
struct {
    char m0[4];
    void *m1[9];
} D_002AE518 = {
    "\011",
    {(void *)0x2092, (void *)48, 0, (void *)48, 0, (void *)48, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE540
struct {
    char m0[4];
    void *m1[9];
} D_002AE540 = {
    "\012",
    {(void *)0x2092, (void *)80, 0, (void *)80, 0, (void *)80, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE568
void *D_002AE568[10] = {(void *)1, (void *)0x2092, (void *)88, 0, (void *)88, 0, (void *)88, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE590
void *D_002AE590[10] = {(void *)1, (void *)0x2092, (void *)92, 0, (void *)92, 0, (void *)92, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE5B8
void *D_002AE5B8[10] = {(void *)1, (void *)0x2092, (void *)96, 0, (void *)96, 0, (void *)96, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE5E0
void *D_002AE5E0[10] = {(void *)1, (void *)0x2092, (void *)100, 0, (void *)100, 0, (void *)100, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE608
void *D_002AE608[10] = {(void *)1, (void *)0x2092, (void *)104, 0, (void *)104, 0, (void *)104, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE630
void *D_002AE630[10] = {(void *)1, (void *)0x124, (void *)0xffff0000, (void *)GetTnOffsetScale, (void *)0xffff0000, (void *)SetTnOffsetScale, (void *)0xffff0000, (void *)SetTnOffsetScale, 0, 0};

// data-ok: retail's bytes at 0X2AE658
void *D_002AE658[10] = {(void *)2, (void *)0x2092, (void *)112, 0, (void *)112, 0, (void *)112, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE680
void *D_002AE680[10] = {(void *)1, (void *)0x2092, (void *)128, 0, (void *)128, 0, (void *)128, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE6A8
void *D_002AE6A8[10] = {(void *)1, (void *)0x2092, (void *)132, 0, (void *)132, 0, (void *)132, 0, (void *)0xffff0000, (void *)PtnfnFromTn};

// data-ok: retail's bytes at 0X2AE6D0
struct {
    char m0[4];
    void *m1[9];
} D_002AE6D0 = {
    "\012",
    {(void *)0x2092, (void *)136, 0, (void *)136, 0, (void *)136, 0, (void *)0xffff0000, (void *)PtnfnFromTn}
};

// data-ok: retail's bytes at 0X2AE6F8
unsigned int D_002AE6F8[10] = {1, 146, 0x130, 0, 0x130, 0, 0x130, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE720
unsigned int D_002AE720[10] = {0, 146, 0x120, 0, 0x120, 0, 0x120, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE748
unsigned int D_002AE748[10] = {0x100e, 146, 0x164, 0, 0x164, 0, 0x164, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE770
unsigned int D_002AE770[10] = {0, 146, 0x168, 0, 0x168, 0, 0x168, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE798
unsigned int D_002AE798[10] = {0, 146, 0x16c, 0, 0x16c, 0, 0x16c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE7C0
unsigned int D_002AE7C0[10] = {5, 146, 0x128, 0, 0x128, 0, 0x128, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE7E8
unsigned int D_002AE7E8[10] = {0, 146, 0x124, 0, 0x124, 0, 0x124, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE810
unsigned int D_002AE810[10] = {0x100a, 146, 0x180, 0, 0x180, 0, 0x180, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE838
unsigned int D_002AE838[10] = {1, 146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE860
unsigned int D_002AE860[10] = {1, 146, 0x174, 0, 0x174, 0, 0x174, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE888
unsigned int D_002AE888[10] = {1, 146, 0x178, 0, 0x178, 0, 0x178, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE8B0
unsigned int D_002AE8B0[10] = {1, 146, 0x17c, 0, 0x17c, 0, 0x17c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE8D8
unsigned int D_002AE8D8[10] = {0, 146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE900
unsigned int D_002AE900[10] = {1, 146, 0x188, 0, 0x188, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE928
unsigned int D_002AE928[10] = {0, 146, 0x18c, 0, 0x18c, 0, 0x18c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE950
unsigned int D_002AE950[10] = {0x2002, 146, 0x190, 0, 0x190, 0, 0x190, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE978
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AE978 = {
    "\011",
    {146, 0x1a0, 0, 0x1a0, 0, 0x1a0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AE9A0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AE9A0 = {
    "\012",
    {146, 0x1b0, 0, 0x1b0, 0, 0x1b0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AE9C8
unsigned int D_002AE9C8[10] = {0x100f, 2, 0x134, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AE9F0
void *D_002AE9F0[10] = {(void *)0x100f, (void *)162, (void *)0x13c, 0, (void *)0xffff0000, (void *)SetCameraZoneForcedState, (void *)0x13c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEA18
unsigned int D_002AEA18[10] = {0x1011, 146, 232, 0, 232, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEA40
unsigned int D_002AEA40[10] = {1, 146, 236, 0, 236, 0, 236, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEA68
unsigned int D_002AEA68[10] = {0, 146, 240, 0, 240, 0, 240, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEA90
unsigned int D_002AEA90[10] = {6, 146, 244, 0, 244, 0, 244, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEAB8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AEAB8 = {
    "\012",
    {146, 236, 0, 236, 0, 236, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AEAE0
unsigned int D_002AEAE0[10] = {1, 146, 232, 0, 232, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEB08
unsigned int D_002AEB08[10] = {0x1053, 146, 244, 0, 244, 0, 244, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEB30
unsigned int D_002AEB30[10] = {2, 146, 0x240, 0, 0x240, 0, 0x240, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEB58
unsigned int D_002AEB58[10] = {1, 146, 0x220, 0, 0x220, 0, 0x220, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEB80
void *D_002AEB80[10] = {(void *)1, (void *)0x122, (void *)0x1f0, 0, (void *)0xffff0000, (void *)SetStepSpinRatio__FP4STEPf, (void *)0xffff0000, (void *)SetStepSpinRatio__FP4STEPf, 0, 0};

// data-ok: retail's bytes at 0X2AEBA8
void *D_002AEBA8[10] = {(void *)1, (void *)0x122, (void *)0x260, 0, (void *)0xffff0000, (void *)SetStepGravityRatio__FP4STEPf, (void *)0xffff0000, (void *)SetStepGravityRatio__FP4STEPf, 0, 0};

// data-ok: retail's bytes at 0X2AEBD0
unsigned int D_002AEBD0[10] = {6, 128, 0, 0, 0, 0, 0x264, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEBF8
void *D_002AEBF8[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00102858, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEC20
void *D_002AEC20[10] = {0, (void *)162, (void *)0x204, 0, (void *)0xffff0000, (void *)func_00203FA0, (void *)0x204, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEC48
void *D_002AEC48[10] = {(void *)1, (void *)34, (void *)0x1a8, 0, (void *)0xffff0000, (void *)SetStepRadTarget_thunk, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEC70
unsigned int D_002AEC70[10] = {2, 18, 0x190, 0, 0x190, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEC98
unsigned int D_002AEC98[10] = {0, 146, 0x298, 0, 0x298, 0, 0x298, 0, 0, 0};

// data-ok: retail's bytes at 0X2AECC0
unsigned int D_002AECC0[10] = {0, 146, 0x29c, 0, 0x29c, 0, 0x29c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AECE8
void *D_002AECE8[10] = {(void *)18, (void *)0x401, (void *)RefCallAddGuardAimOid, 0, (void *)RefCallAddGuardAimOidResolve, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AED10
void *D_002AED10[10] = {(void *)18, (void *)0x401, (void *)RefCallClearGuardAimObjects, 0, (void *)RefCallClearGuardAimObjects, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AED38
struct {
    char m0[4];
    void *m1[9];
} D_002AED38 = {
    "\012",
    {(void *)0x2092, (void *)80, 0, (void *)80, 0, (void *)80, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject}
};

// data-ok: retail's bytes at 0X2AED60
struct {
    char m0[4];
    void *m1[9];
} D_002AED60 = {
    "\012",
    {(void *)0x2092, (void *)88, 0, (void *)88, 0, (void *)88, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject}
};

// data-ok: retail's bytes at 0X2AED88
struct {
    char m0[4];
    void *m1[9];
} D_002AED88 = {
    "\012",
    {(void *)0x2092, (void *)96, 0, (void *)96, 0, (void *)96, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject}
};

// data-ok: retail's bytes at 0X2AEDB0
void *D_002AEDB0[10] = {(void *)1, (void *)0x2120, 0, 0, (void *)0xffff0000, (void *)func_0020AF08, (void *)0xffff0000, (void *)func_0020AF08, (void *)0xffff0000, (void *)PloEnsureGuardAimObject};

// data-ok: retail's bytes at 0X2AEDD8
void *D_002AEDD8[10] = {(void *)1, (void *)0x2092, (void *)104, 0, (void *)104, 0, (void *)104, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject};

// data-ok: retail's bytes at 0X2AEE00
void *D_002AEE00[10] = {0, (void *)0x2092, (void *)120, 0, (void *)120, 0, (void *)120, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject};

// data-ok: retail's bytes at 0X2AEE28
void *D_002AEE28[10] = {0, (void *)0x2092, (void *)112, 0, (void *)112, 0, (void *)112, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject};

// data-ok: retail's bytes at 0X2AEE50
void *D_002AEE50[10] = {0, (void *)0x2092, (void *)168, 0, (void *)168, 0, (void *)168, 0, (void *)0xffff0000, (void *)PloEnsureGuardAimObject};

// data-ok: retail's bytes at 0X2AEE78
void *D_002AEE78[10] = {(void *)18, (void *)0x401, (void *)RefCallUseGuardAnimation, 0, (void *)RefCallUseGuardAnimationImmediate, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEEA0
void *D_002AEEA0[10] = {(void *)18, (void *)0x401, (void *)func_00102C38, 0, (void *)func_00102D30, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEEC8
void *D_002AEEC8[10] = {(void *)18, (void *)0x401, (void *)func_00102E28, 0, (void *)func_00102F38, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEEF0
void *D_002AEEF0[10] = {(void *)18, (void *)0x401, (void *)func_00103048, 0, (void *)func_00103100, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEF18
void *D_002AEF18[10] = {(void *)18, (void *)0x401, (void *)func_001031B8, 0, (void *)func_00103270, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEF40
void *D_002AEF40[10] = {(void *)18, (void *)0x401, (void *)func_00103328, 0, (void *)func_001033E0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEF68
unsigned int D_002AEF68[10] = {0x1011, 146, 0x350, 0, 0x350, 0, 0x350, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEF90
unsigned int D_002AEF90[10] = {0x1011, 146, 0x354, 0, 0x354, 0, 0x354, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEFB8
unsigned int D_002AEFB8[10] = {0x1011, 146, 0x358, 0, 0x358, 0, 0x358, 0, 0, 0};

// data-ok: retail's bytes at 0X2AEFE0
void *D_002AEFE0[10] = {(void *)5, (void *)0x124, (void *)0xffff0000, (void *)func_00206458, (void *)0xffff0000, (void *)func_00206488, (void *)0xffff0000, (void *)func_00206488, 0, 0};

// data-ok: retail's bytes at 0X2AF008
void *D_002AF008[10] = {(void *)5, (void *)0x124, (void *)0xffff0000, (void *)func_002064A0, (void *)0xffff0000, (void *)func_002064C0, (void *)0xffff0000, (void *)func_002064C0, 0, 0};

// data-ok: retail's bytes at 0X2AF030
unsigned int D_002AF030[10] = {5, 146, 0x338, 0, 0x338, 0, 0x338, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF058
unsigned int D_002AF058[10] = {5, 146, 0x33c, 0, 0x33c, 0, 0x33c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF080
unsigned int D_002AF080[10] = {5, 146, 0x340, 0, 0x340, 0, 0x340, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF0A8
unsigned int D_002AF0A8[10] = {5, 146, 0x340, 0, 0x340, 0, 0x340, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF0D0
unsigned int D_002AF0D0[10] = {5, 146, 0x344, 0, 0x344, 0, 0x344, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF0F8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF0F8 = {
    "m ",
    {146, 0x348, 0, 0x348, 0, 0x348, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF120
void *D_002AF120[10] = {(void *)0x2002, (void *)34, (void *)0x38c, 0, (void *)0xffff0000, (void *)SetGuardCurrentTarget, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF148
void *D_002AF148[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallAddGuardSensedObject, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF170
void *D_002AF170[10] = {(void *)18, (void *)0x401, (void *)RefCallAddGuardPriorityClass, 0, (void *)RefCallAddGuardPriorityClass, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF198
void *D_002AF198[10] = {(void *)18, (void *)0x401, (void *)RefCallRemoveGuardPriorityClass, 0, (void *)RefCallRemoveGuardPriorityClass, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF1C0
void *D_002AF1C0[10] = {(void *)18, (void *)0x401, (void *)func_00103630, 0, (void *)func_00103630, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF1E8
void *D_002AF1E8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallRemoveGuardSensedObject, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF210
void *D_002AF210[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallClearGuardSensing, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF238
void *D_002AF238[10] = {(void *)18, (void *)0x401, (void *)RefCallAddGuardIgnoredClass, 0, (void *)RefCallAddGuardIgnoredClass, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF260
void *D_002AF260[10] = {(void *)18, (void *)0x401, (void *)RefCallRemoveGuardIgnoredClass, 0, (void *)RefCallRemoveGuardIgnoredClass, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF288
void *D_002AF288[10] = {(void *)18, (void *)0x401, (void *)RefCallClearGuardIgnoredClasses, 0, (void *)RefCallClearGuardIgnoredClasses, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF2B0
void *D_002AF2B0[10] = {(void *)18, (void *)0x401, (void *)RefCallAddGuardClassFilter, 0, (void *)RefCallAddGuardClassFilter, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF2D8
void *D_002AF2D8[10] = {(void *)18, (void *)0x401, (void *)RefCallRemoveGuardClassFilter, 0, (void *)RefCallRemoveGuardClassFilter, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF300
void *D_002AF300[10] = {(void *)18, (void *)0x401, (void *)RefCallClearGuardClassFilters, 0, (void *)RefCallClearGuardClassFilters, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF328
struct {
    char m0[4];
    void *m1[9];
} D_002AF328 = {
    "q ",
    {(void *)162, (void *)0x2e8, 0, (void *)0xffff0000, (void *)SetGuardIdleVariant, (void *)0x2e8, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF350
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF350 = {
    "\012",
    {146, 0x2cc, 0, 0x2cc, 0, 0x2cc, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF378
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF378 = {
    "\012",
    {146, 0x2d4, 0, 0x2d4, 0, 0x2d4, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF3A0
unsigned int D_002AF3A0[10] = {5, 146, 0x3d8, 0, 0x3d8, 0, 0x3d8, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF3C8
unsigned int D_002AF3C8[10] = {2, 146, 0x3e0, 0, 0x3e0, 0, 0x3e0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF3F0
void *D_002AF3F0[10] = {(void *)0x9010, (void *)4, (void *)0xffff0000, (void *)RefGuardSgsList, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF418
void *D_002AF418[10] = {0, (void *)1, 0, 0, (void *)RefCallFIsGuardInSgs, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF440
unsigned int D_002AF440[10] = {0, 146, 0xf38, 0, 0xf38, 0, 0xf38, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF468
unsigned int D_002AF468[10] = {0, 146, 0xe64, 0, 0xe64, 0, 0xe64, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF490
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF490 = {
    "u ",
    {146, 0xe60, 0, 0xe60, 0, 0xe60, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF4B8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF4B8 = {
    "\012",
    {146, 0xe7c, 0, 0xe7c, 0, 0xe7c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF4E0
unsigned int D_002AF4E0[10] = {0, 146, 0x364, 0, 0x364, 0, 0x364, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF508
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF508 = {
    "\012",
    {146, 0x370, 0, 0x370, 0, 0x370, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF530
unsigned int D_002AF530[10] = {1, 146, 0x378, 0, 0x378, 0, 0x378, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF558
unsigned int D_002AF558[10] = {0, 146, 0x37c, 0, 0x37c, 0, 0x37c, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF580
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF580 = {
    "\012",
    {146, 0x380, 0, 0x380, 0, 0x380, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF5A8
unsigned int D_002AF5A8[10] = {1, 146, 0x388, 0, 0x388, 0, 0x388, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF5D0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF5D0 = {
    "\012",
    {146, 0x368, 0, 0x368, 0, 0x368, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF5F8
unsigned int D_002AF5F8[10] = {0, 18, 0x4a0, 0, 0x4a0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF620
unsigned int D_002AF620[10] = {1, 146, 0x314, 0, 0x314, 0, 0x314, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF648
unsigned int D_002AF648[10] = {1, 146, 0x318, 0, 0x318, 0, 0x318, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF670
unsigned int D_002AF670[10] = {5, 146, 0xe84, 0, 0xe84, 0, 0xe84, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF698
unsigned int D_002AF698[10] = {5, 146, 0xe88, 0, 0xe88, 0, 0xe88, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF6C0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF6C0 = {
    "\012",
    {146, 0x31c, 0, 0x31c, 0, 0x31c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF6E8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF6E8 = {
    "\012",
    {146, 0x324, 0, 0x324, 0, 0x324, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF710
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF710 = {
    "\012",
    {146, 0xf48, 0, 0xf48, 0, 0xf48, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF738
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF738 = {
    "\012",
    {146, 0xf50, 0, 0xf50, 0, 0xf50, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF760
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF760 = {
    "\012",
    {146, 0xf58, 0, 0xf58, 0, 0xf58, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF788
void *D_002AF788[10] = {(void *)0x2011, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)func_0020A518, (void *)0xffff0000, (void *)func_0020A518, 0, 0};

// data-ok: retail's bytes at 0X2AF7B0
void *D_002AF7B0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetGuardRefLists, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF7D8
unsigned int D_002AF7D8[10] = {0x2016, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF800
unsigned int D_002AF800[10] = {0x2016, 146, 0x3f4, 0, 0x3f4, 0, 0x3f4, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF828
unsigned int D_002AF828[10] = {0x2016, 146, 0x3f8, 0, 0x3f8, 0, 0x3f8, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF850
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AF850 = {
    "c ",
    {146, 0x494, 0, 0x494, 0, 0x494, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AF878
unsigned int D_002AF878[10] = {0, 146, 0x490, 0, 0x490, 0, 0x490, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF8A0
void *D_002AF8A0[10] = {(void *)18, (void *)0x401, (void *)func_00103C18, 0, (void *)func_00103C18, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF8C8
void *D_002AF8C8[10] = {(void *)18, (void *)0x401, (void *)func_00103CA0, 0, (void *)func_00103CA0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF8F0
void *D_002AF8F0[10] = {(void *)18, (void *)0x401, (void *)func_00103D28, 0, (void *)func_00103D28, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF918
void *D_002AF918[10] = {(void *)0x8006, (void *)4, (void *)0xffff0000, (void *)RefGuardQueuedActions, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AF940
void *D_002AF940[10] = {(void *)0x1016, (void *)0x2092, (void *)248, 0, (void *)248, 0, (void *)248, 0, (void *)0xffff0000, (void *)GetGuardSensor};

// data-ok: retail's bytes at 0X2AF968
void *D_002AF968[10] = {0, (void *)0x2092, (void *)240, 0, (void *)240, 0, (void *)240, 0, (void *)0xffff0000, (void *)GetGuardSensor};

// data-ok: retail's bytes at 0X2AF990
void *D_002AF990[10] = {0, (void *)0x2092, (void *)244, 0, (void *)244, 0, (void *)244, 0, (void *)0xffff0000, (void *)GetGuardSensor};

// data-ok: retail's bytes at 0X2AF9B8
void *D_002AF9B8[10] = {(void *)0x2016, (void *)0x124, (void *)0xffff0000, (void *)GetGuardSensorVolume, (void *)0xffff0000, (void *)SetGuardSensorVolume, (void *)0xffff0000, (void *)SetGuardSensorVolume, 0, 0};

// data-ok: retail's bytes at 0X2AF9E0
void *D_002AF9E0[10] = {(void *)0x2016, (void *)0x124, (void *)0xffff0000, (void *)func_00259D70, (void *)0xffff0000, (void *)func_00259D48, (void *)0xffff0000, (void *)func_00259D48, 0, 0};

// data-ok: retail's bytes at 0X2AFA08
void *D_002AFA08[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00103DB0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFA30
void *D_002AFA30[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00103E38, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFA58
void *D_002AFA58[10] = {0, (void *)1, 0, 0, (void *)func_00103EC0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFA80
unsigned int D_002AFA80[10] = {0, 146, 0xf30, 0, 0xf30, 0, 0xf30, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFAA8
unsigned int D_002AFAA8[10] = {0, 146, 0xf34, 0, 0xf34, 0, 0xf34, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFAD0
void *D_002AFAD0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetGuardGotoTarget, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFAF8
unsigned int D_002AFAF8[10] = {0x1047, 146, 0xe68, 0, 0xe68, 0, 0xe68, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFB20
unsigned int D_002AFB20[10] = {0, 146, 0xf40, 0, 0xf40, 0, 0xf40, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFB48
unsigned int D_002AFB48[10] = {0x2003, 146, 0xf90, 0, 0xf90, 0, 0xf90, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFB70
void *D_002AFB70[10] = {(void *)5, (void *)4, (void *)0xffff0000, (void *)CHitClingingGuard, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFB98
unsigned int D_002AFB98[10] = {0x2003, 146, 0xe74, 0, 0xe74, 0, 0xe74, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFBC0
unsigned int D_002AFBC0[10] = {0x1062, 146, 0xe78, 0, 0xe78, 0, 0xe78, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFBE8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AFBE8 = {
    "\012",
    {146, 0xe6c, 0, 0xe6c, 0, 0xe6c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AFC10
void *D_002AFC10[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00103FE8, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFC38
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AFC38 = {
    "$ ",
    {146, 0xfec, 0, 0xfec, 0, 0xfec, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AFC60
unsigned int D_002AFC60[10] = {0, 146, 0x334, 0, 0x334, 0, 0x334, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFC88
unsigned int D_002AFC88[10] = {0, 146, 0x3d0, 0, 0x3d0, 0, 0x3d0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFCB0
void *D_002AFCB0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetGuardSensorLoState, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFCD8
void *D_002AFCD8[10] = {(void *)0x106b, (void *)1, 0, 0, (void *)RefPchzFriendlyFromWidOwner, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFD00
unsigned int D_002AFD00[10] = {0, 18, 0xfc8, 0, 0xfc8, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFD28
unsigned int D_002AFD28[10] = {0x2002, 18, 0xfcc, 0, 0xfcc, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFD50
unsigned int D_002AFD50[10] = {0, 146, 0x4a4, 0, 0x4a4, 0, 0x4a4, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFD78
unsigned int D_002AFD78[10] = {5, 146, 0x3f0, 0, 0x3f0, 0, 0x3f0, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFDA0
unsigned int D_002AFDA0[10] = {0, 146, 0x3d4, 0, 0x3d4, 0, 0x3d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFDC8
unsigned int D_002AFDC8[10] = {0x106f, 146, 0x1000, 0, 0x1000, 0, 0x1000, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFDF0
unsigned int D_002AFDF0[10] = {0x1016, 146, 248, 0, 248, 0, 248, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFE18
unsigned int D_002AFE18[10] = {0, 146, 240, 0, 240, 0, 240, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFE40
unsigned int D_002AFE40[10] = {0, 146, 244, 0, 244, 0, 244, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFE68
unsigned int D_002AFE68[10] = {0x2016, 146, 232, 0, 232, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFE90
unsigned int D_002AFE90[10] = {0x2016, 146, 236, 0, 236, 0, 236, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFEB8
void *D_002AFEB8[10] = {(void *)0x106b, (void *)1, 0, 0, (void *)RefCallNNextSensorState, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFEE0
unsigned int D_002AFEE0[10] = {0x2002, 146, 224, 0, 224, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFF08
void *D_002AFF08[10] = {(void *)0x2002, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)AddSensorLo, (void *)0xffff0000, (void *)AddSensorLo, 0, 0};

// data-ok: retail's bytes at 0X2AFF30
void *D_002AFF30[10] = {(void *)0x2002, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)RemoveSensorLo, (void *)0xffff0000, (void *)RemoveSensorLo, 0, 0};

// data-ok: retail's bytes at 0X2AFF58
void *D_002AFF58[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetSensorLoState, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFF80
void *D_002AFF80[10] = {(void *)0x106b, (void *)1, 0, 0, (void *)RefPchzFriendlyFromWid, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2AFFA8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AFFA8 = {
    "\012",
    {146, 80, 0, 80, 0, 80, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AFFD0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002AFFD0 = {
    "\012",
    {146, 88, 0, 88, 0, 88, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2AFFF8
struct {
    char m0[4];
    unsigned int m1;
} D_002AFFF8 = {
    "\012",
    146
};

// data-ok: retail's bytes at 0X2B0000
struct {
    char m0[4];
    char m1[4];
    char m2[4];
    char m3[4];
    char m4[4];
    char m5[4];
    char m6[4];
    char m7[4];
} D_002B0000 = {
    "`",
    "",
    "`",
    "",
    "`",
    "",
    "",
    ""
};

// data-ok: retail's bytes at 0X2B0020
void *D_002B0020[10] = {(void *)1, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)func_0020AF08, (void *)0xffff0000, (void *)func_0020AF08, 0, 0};

// data-ok: retail's bytes at 0X2B0048
unsigned int D_002B0048[10] = {1, 146, 104, 0, 104, 0, 104, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0070
unsigned int D_002B0070[10] = {0, 146, 120, 0, 120, 0, 120, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0098
unsigned int D_002B0098[10] = {0, 146, 112, 0, 112, 0, 112, 0, 0, 0};

// data-ok: retail's bytes at 0X2B00C0
unsigned int D_002B00C0[10] = {1, 146, 108, 0, 108, 0, 108, 0, 0, 0};

// data-ok: retail's bytes at 0X2B00E8
unsigned int D_002B00E8[10] = {0, 146, 116, 0, 116, 0, 116, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0110
void *D_002B0110[10] = {(void *)18, (void *)0x401, (void *)func_00104350, 0, (void *)func_00104350, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0138
unsigned int D_002B0138[10] = {0, 146, 168, 0, 168, 0, 168, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0160
void *D_002B0160[10] = {(void *)18, (void *)0x401, (void *)func_00104408, 0, (void *)func_001044B0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0188
void *D_002B0188[10] = {(void *)18, (void *)0x401, (void *)func_00104558, 0, (void *)func_00104638, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B01B0
void *D_002B01B0[10] = {0, (void *)1, 0, 0, (void *)RefCallFVolumeContainsPoint, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B01D8
void *D_002B01D8[10] = {0, (void *)1, 0, 0, (void *)RefCallCheckSphere, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0200
void *D_002B0200[10] = {(void *)0x2088, (void *)1, 0, 0, (void *)RefPsmaApplySm, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0228
void *D_002B0228[10] = {(void *)0x2088, (void *)1, 0, 0, (void *)RefCallApplyWithFilter, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0250
void *D_002B0250[10] = {(void *)18, (void *)0x400, (void *)func_001049B0, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0278
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0278 = {
    "0 ",
    {2, 40, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B02A0
void *D_002B02A0[10] = {(void *)6, (void *)36, (void *)0xffff0000, (void *)GetSmaGoal, (void *)0xffff0000, (void *)SetSmaGoal__FP3SMA3OID, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B02C8
void *D_002B02C8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetSmaGoalIfReachable, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B02F0
void *D_002B02F0[10] = {(void *)1, (void *)1, 0, 0, (void *)RefCallTimeToGoal, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0318
void *D_002B0318[10] = {(void *)6, (void *)4, (void *)0xffff0000, (void *)GetSmaCur, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0340
void *D_002B0340[10] = {(void *)6, (void *)4, (void *)0xffff0000, (void *)OidSmaState, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0368
void *D_002B0368[10] = {(void *)1, (void *)34, (void *)68, 0, (void *)0xffff0000, (void *)SetSmaSvt, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0390
unsigned int D_002B0390[10] = {0x2086, 2, 48, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B03B8
void *D_002B03B8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSnapSmaToGoal, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B03E0
void *D_002B03E0[10] = {(void *)18, (void *)1, 0, 0, (void *)bevy_game_fields_104bf8, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0408
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0408 = {
    "o ",
    {2, 36, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0430
void *D_002B0430[10] = {(void *)0x1054, (void *)34, (void *)72, 0, (void *)0xffff0000, (void *)SetSmaMask, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0458
unsigned int D_002B0458[10] = {1, 146, 0x15c, 0, 0x15c, 0, 0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0480
unsigned int D_002B0480[10] = {1, 146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0};

// data-ok: retail's bytes at 0X2B04A8
unsigned int D_002B04A8[10] = {0x1018, 146, 0x150, 0, 0x150, 0, 0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2B04D0
unsigned int D_002B04D0[10] = {0x1019, 146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0};

// data-ok: retail's bytes at 0X2B04F8
unsigned int D_002B04F8[10] = {0, 146, 0x164, 0, 0x164, 0, 0x164, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0520
unsigned int D_002B0520[10] = {1, 146, 0x16c, 0, 0x16c, 0, 0x16c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0548
void *D_002B0548[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallPrime, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0570
void *D_002B0570[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallDetonateBomb, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0598
unsigned int D_002B0598[10] = {0x1011, 146, 0x1ec, 0, 0x1ec, 0, 0x1ec, 0, 0, 0};

// data-ok: retail's bytes at 0X2B05C0
unsigned int D_002B05C0[10] = {1, 146, 0x158, 0, 0x158, 0, 0x158, 0, 0, 0};

// data-ok: retail's bytes at 0X2B05E8
unsigned int D_002B05E8[10] = {0, 130, 0x1f4, 0, 0, 0, 0x1f4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0610
unsigned int D_002B0610[10] = {0x201e, 146, 0x168, 0, 0x168, 0, 0x168, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0638
unsigned int D_002B0638[10] = {5, 146, 0x1f0, 0, 0x1f0, 0, 0x1f0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0660
unsigned int D_002B0660[10] = {0, 146, 0x1e0, 0, 0x1e0, 0, 0x1e0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0688
void *D_002B0688[10] = {(void *)0x2002, (void *)34, (void *)0x200, 0, (void *)0xffff0000, (void *)InferExpl, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B06B0
unsigned int D_002B06B0[10] = {0, 146, 0x1e4, 0, 0x1e4, 0, 0x1e4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B06D8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B06D8 = {
    "0 ",
    {2, 0x1e8, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0700
unsigned int D_002B0700[10] = {0x2002, 18, 0x210, 0, 0x210, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0728
unsigned int D_002B0728[10] = {2, 18, 0x220, 0, 0x220, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0750
unsigned int D_002B0750[10] = {0, 146, 0x264, 0, 0x264, 0, 0x264, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0778
void *D_002B0778[10] = {(void *)18, (void *)0x400, (void *)func_00104D70, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B07A0
void *D_002B07A0[10] = {(void *)18, (void *)0x400, (void *)func_00104DF8, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B07C8
void *D_002B07C8[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00104E80, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B07F0
unsigned int D_002B07F0[10] = {1, 146, 0x260, 0, 0x260, 0, 0x260, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0818
unsigned int D_002B0818[10] = {1, 146, 0x26c, 0, 0x26c, 0, 0x26c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0840
unsigned int D_002B0840[10] = {1, 146, 0x274, 0, 0x274, 0, 0x274, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0868
unsigned int D_002B0868[10] = {1, 146, 0x270, 0, 0x270, 0, 0x270, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0890
unsigned int D_002B0890[10] = {1, 146, 0x270, 0, 0x270, 0, 0x270, 0, 0, 0};

// data-ok: retail's bytes at 0X2B08B8
unsigned int D_002B08B8[10] = {1, 146, 0x274, 0, 0x274, 0, 0x274, 0, 0, 0};

// data-ok: retail's bytes at 0X2B08E0
unsigned int D_002B08E0[10] = {2, 146, 0x280, 0, 0x280, 0, 0x280, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0908
unsigned int D_002B0908[10] = {0x101a, 130, 0x2a8, 0, 0, 0, 0x2a8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0930
unsigned int D_002B0930[10] = {0x2013, 146, 0x2f4, 0, 0x2f4, 0, 0x2f4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0958
void *D_002B0958[10] = {(void *)18, (void *)0x400, (void *)RefCallAddButtonAseg, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0980
void *D_002B0980[10] = {(void *)18, (void *)0x400, (void *)func_00104FE8, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B09A8
struct {
    char m0[4];
    void *m1[9];
} D_002B09A8 = {
    "0 ",
    {(void *)0x120, 0, 0, (void *)0xffff0000, (void *)AddButtonPushLo, (void *)0xffff0000, (void *)AddButtonPushLo, 0, 0}
};

// data-ok: retail's bytes at 0X2B09D0
void *D_002B09D0[10] = {(void *)7, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)AddButtonPushClass, (void *)0xffff0000, (void *)AddButtonPushClass, 0, 0};

// data-ok: retail's bytes at 0X2B09F8
unsigned int D_002B09F8[10] = {1, 146, 0x1e8, 0, 0x1e8, 0, 0x1e8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0A20
unsigned int D_002B0A20[10] = {1, 146, 0x1dc, 0, 0x1dc, 0, 0x1dc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0A48
unsigned int D_002B0A48[10] = {0, 146, 0x1ec, 0, 0x1ec, 0, 0x1ec, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0A70
unsigned int D_002B0A70[10] = {0, 146, 0x1f0, 0, 0x1f0, 0, 0x1f0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0A98
unsigned int D_002B0A98[10] = {0, 146, 0x1f4, 0, 0x1f4, 0, 0x1f4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0AC0
void *D_002B0AC0[10] = {(void *)18, (void *)0x401, (void *)RefCallSetButtonRsmg, 0, (void *)RefCallSetButtonRsmg, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0AE8
void *D_002B0AE8[10] = {(void *)18, (void *)0x401, (void *)func_00105158, 0, (void *)func_00105158, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0B10
void *D_002B0B10[10] = {(void *)0x101b, (void *)34, (void *)0x1e0, 0, (void *)0xffff0000, (void *)SetButtonButtons, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0B38
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0B38 = {
    "0 ",
    {2, 0x2f8, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0B60
void *D_002B0B60[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallTriggerButton, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0B88
void *D_002B0B88[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallUntriggerButton, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0BB0
void *D_002B0BB0[10] = {(void *)18, (void *)0x400, (void *)func_001052F0, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0BD8
void *D_002B0BD8[10] = {(void *)18, (void *)0x400, (void *)func_00105398, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0C00
void *D_002B0C00[10] = {(void *)0x2002, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)AddVolbtnPushLo, (void *)0xffff0000, (void *)AddVolbtnPushLo, 0, 0};

// data-ok: retail's bytes at 0X2B0C28
void *D_002B0C28[10] = {(void *)7, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)AddVolbtnPushClass, (void *)0xffff0000, (void *)AddVolbtnPushClass, 0, 0};

// data-ok: retail's bytes at 0X2B0C50
unsigned int D_002B0C50[10] = {1, 146, 0x1c8, 0, 0x1c8, 0, 0x1c8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0C78
unsigned int D_002B0C78[10] = {1, 146, 0x1bc, 0, 0x1bc, 0, 0x1bc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0CA0
unsigned int D_002B0CA0[10] = {0, 146, 0x1cc, 0, 0x1cc, 0, 0x1cc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0CC8
unsigned int D_002B0CC8[10] = {0, 146, 0x1d0, 0, 0x1d0, 0, 0x1d0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0CF0
unsigned int D_002B0CF0[10] = {0, 146, 0x1d4, 0, 0x1d4, 0, 0x1d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0D18
void *D_002B0D18[10] = {(void *)18, (void *)0x401, (void *)RefCallSetVolbtnRsmg, 0, (void *)RefCallSetVolbtnRsmg, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0D40
void *D_002B0D40[10] = {(void *)18, (void *)0x401, (void *)func_00105508, 0, (void *)func_00105508, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0D68
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0D68 = {
    "r ",
    {146, 0x1dc, 0, 0x1dc, 0, 0x1dc, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0D90
void *D_002B0D90[10] = {(void *)0x101b, (void *)34, (void *)0x1c0, 0, (void *)0xffff0000, (void *)SetVolbtnButtons, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0DB8
unsigned int D_002B0DB8[10] = {0, 130, 0x2c8, 0, 0, 0, 0x2c8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0DE0
void *D_002B0DE0[10] = {(void *)0xa002, (void *)4, (void *)0xffff0000, (void *)FGetVolbtnPushObjectsWithinList, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0E08
void *D_002B0E08[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallTriggerVolbtn, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0E30
void *D_002B0E30[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallUntriggerVolbtn, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0E58
unsigned int D_002B0E58[10] = {0x2002, 2, 0x1d8, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0E80
void *D_002B0E80[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddLaserFilterOid, 0, 0};

// data-ok: retail's bytes at 0X2B0EA8
void *D_002B0EA8[10] = {(void *)7, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddLaserFilterCid, 0, 0};

// data-ok: retail's bytes at 0X2B0ED0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0ED0 = {
    "0 ",
    {146, 0x190, 0, 0x190, 0, 0x190, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0EF8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0EF8 = {
    "0 ",
    {146, 0x194, 0, 0x194, 0, 0x194, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0F20
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0F20 = {
    "0 ",
    {146, 0x1a0, 0, 0x1a0, 0, 0x1a0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0F48
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B0F48 = {
    "0 ",
    {146, 0x1b0, 0, 0x1b0, 0, 0x1b0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B0F70
unsigned int D_002B0F70[10] = {1, 146, 0x1c0, 0, 0x1c0, 0, 0x1c0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0F98
void *D_002B0F98[10] = {(void *)18, (void *)0x400, (void *)RefCallAddBeam, 0, 0, 0, (void *)10, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0FC0
void *D_002B0FC0[10] = {(void *)18, (void *)0x400, (void *)RefCallAddBarrierObject, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B0FE8
void *D_002B0FE8[10] = {(void *)18, (void *)0x400, (void *)RefCallAddBarrierClass, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1010
unsigned int D_002B1010[10] = {0, 130, 0x178, 0, 0, 0, 0x178, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1038
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B1038 = {
    "0 ",
    {2, 0x17c, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B1060
unsigned int D_002B1060[10] = {0x2002, 146, 96, 0, 96, 0, 96, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1088
unsigned int D_002B1088[10] = {2, 146, 80, 0, 80, 0, 80, 0, 0, 0};

// data-ok: retail's bytes at 0X2B10B0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B10B0 = {
    "\011",
    {146, 112, 0, 112, 0, 112, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B10D8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B10D8 = {
    "\012",
    {146, 128, 0, 128, 0, 128, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B1100
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B1100 = {
    "\011",
    {146, 144, 0, 144, 0, 144, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B1128
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B1128 = {
    "\012",
    {146, 160, 0, 160, 0, 160, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B1150
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B1150 = {
    "\012",
    {146, 168, 0, 168, 0, 168, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B1178
unsigned int D_002B1178[10] = {1, 146, 176, 0, 176, 0, 176, 0, 0, 0};

// data-ok: retail's bytes at 0X2B11A0
void *D_002B11A0[10] = {(void *)18, (void *)1, 0, 0, (void *)func_001058F0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B11C8
void *D_002B11C8[10] = {(void *)5, (void *)0x122, (void *)244, 0, (void *)0xffff0000, (void *)SetEffectSpawnerLimit, (void *)0xffff0000, (void *)SetEffectSpawnerLimit, 0, 0};

// data-ok: retail's bytes at 0X2B11F0
void *D_002B11F0[10] = {0, (void *)0x122, (void *)0x114, 0, (void *)0xffff0000, (void *)SetEffectSpawnerTriggered, (void *)0xffff0000, (void *)SetEffectSpawnerTriggered, 0, 0};

// data-ok: retail's bytes at 0X2B1218
void *D_002B1218[10] = {(void *)0x1025, (void *)0x2092, (void *)240, 0, (void *)240, 0, (void *)240, 0, (void *)0xffff0000, (void *)MarkEffectSpawnerChanged};

// data-ok: retail's bytes at 0X2B1240
struct {
    char m0[4];
    void *m1[9];
} D_002B1240 = {
    "\012",
    {(void *)0x2092, (void *)248, 0, (void *)248, 0, (void *)248, 0, (void *)0xffff0000, (void *)MarkEffectSpawnerChanged}
};

// data-ok: retail's bytes at 0X2B1268
void *D_002B1268[10] = {(void *)1, (void *)0x2092, (void *)0x110, 0, (void *)0x110, 0, (void *)0x110, 0, (void *)0xffff0000, (void *)MarkEffectSpawnerChanged};

// data-ok: retail's bytes at 0X2B1290
void *D_002B1290[10] = {(void *)1, (void *)0x2092, (void *)0x104, 0, (void *)0x104, 0, (void *)0x104, 0, (void *)0xffff0000, (void *)MarkEffectSpawnerChanged};

// data-ok: retail's bytes at 0X2B12B8
struct {
    char m0[4];
    void *m1[9];
} D_002B12B8 = {
    "\012",
    {(void *)0x2092, (void *)0x108, 0, (void *)0x108, 0, (void *)0x108, 0, (void *)0xffff0000, (void *)MarkEffectSpawnerChanged}
};

// data-ok: retail's bytes at 0X2B12E0
unsigned int D_002B12E0[10] = {0, 130, 0x100, 0, 0, 0, 0x100, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1308
unsigned int D_002B1308[10] = {6, 130, 0x118, 0, 0, 0, 0x118, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1330
void *D_002B1330[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00105978, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1358
void *D_002B1358[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallPauseForever, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1380
void *D_002B1380[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallUnpause, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B13A8
void *D_002B13A8[10] = {0, (void *)4, (void *)0xffff0000, (void *)IsEffectSpawnerHeld, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B13D0
void *D_002B13D0[10] = {(void *)0x1021, (void *)0x104, (void *)0xffff0000, (void *)GetEmitterEmitpk, 0, 0, (void *)0xffff0000, (void *)SetEmitterEmitpk, 0, 0};

// data-ok: retail's bytes at 0X2B13F8
void *D_002B13F8[10] = {(void *)0x1022, (void *)0x104, (void *)0xffff0000, (void *)GetEmitterEmitok, 0, 0, (void *)0xffff0000, (void *)SetEmitterEmitok, 0, 0};

// data-ok: retail's bytes at 0X2B1420
void *D_002B1420[10] = {(void *)2, (void *)0x2082, (void *)32, 0, 0, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitpointEnsureEmitter};

// data-ok: retail's bytes at 0X2B1448
void *D_002B1448[10] = {(void *)2, (void *)0x2082, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PemitboxEnsureEmitter};

// data-ok: retail's bytes at 0X2B1470
void *D_002B1470[10] = {(void *)2, (void *)0x2082, (void *)16, 0, 0, 0, (void *)16, 0, (void *)0xffff0000, (void *)PemitboxEnsureEmitter};

// data-ok: retail's bytes at 0X2B1498
void *D_002B1498[10] = {(void *)6, (void *)0x2082, (void *)32, 0, 0, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitcurveEnsureEmitter};

// data-ok: retail's bytes at 0X2B14C0
void *D_002B14C0[10] = {(void *)6, (void *)0x2082, (void *)32, 0, 0, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B14E8
void *D_002B14E8[10] = {(void *)18, (void *)0x400, (void *)RefCallAddSwFocusFollower, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1510
void *D_002B1510[10] = {(void *)0x1023, (void *)0x2082, (void *)20, 0, 0, 0, (void *)20, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1538
void *D_002B1538[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1560
void *D_002B1560[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1588
void *D_002B1588[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B15B0
struct {
    char m0[4];
    void *m1[9];
} D_002B15B0 = {
    "\012",
    {(void *)0x2092, (void *)36, 0, (void *)36, 0, (void *)36, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B15D8
void *D_002B15D8[10] = {(void *)0x1024, (void *)0x2092, (void *)24, 0, (void *)24, 0, (void *)24, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1600
struct {
    char m0[4];
    void *m1[9];
} D_002B1600 = {
    "\012",
    {(void *)0x2092, (void *)80, 0, (void *)80, 0, (void *)80, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B1628
void *D_002B1628[10] = {(void *)1, (void *)0x2092, (void *)92, 0, (void *)92, 0, (void *)92, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1650
void *D_002B1650[10] = {(void *)2, (void *)0x2092, (void *)96, 0, (void *)96, 0, (void *)96, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1678
void *D_002B1678[10] = {(void *)1, (void *)0x2092, (void *)88, 0, (void *)88, 0, (void *)88, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B16A0
void *D_002B16A0[10] = {(void *)1, (void *)0x2092, (void *)128, 0, (void *)128, 0, (void *)128, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B16C8
void *D_002B16C8[10] = {(void *)2, (void *)0x2092, (void *)112, 0, (void *)112, 0, (void *)112, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B16F0
struct {
    char m0[4];
    void *m1[9];
} D_002B16F0 = {
    "\012",
    {(void *)0x2092, (void *)144, 0, (void *)144, 0, (void *)144, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B1718
void *D_002B1718[10] = {(void *)5, (void *)0x2092, (void *)132, 0, (void *)132, 0, (void *)132, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1740
void *D_002B1740[10] = {(void *)1, (void *)0x2092, (void *)136, 0, (void *)136, 0, (void *)136, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1768
void *D_002B1768[10] = {(void *)1, (void *)0x2092, (void *)140, 0, (void *)140, 0, (void *)140, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter};

// data-ok: retail's bytes at 0X2B1790
struct {
    char m0[4];
    void *m1[9];
} D_002B1790 = {
    "\012",
    {(void *)0x2092, (void *)152, 0, (void *)152, 0, (void *)152, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B17B8
struct {
    char m0[4];
    void *m1[9];
} D_002B17B8 = {
    "\012",
    {(void *)0x2092, (void *)160, 0, (void *)160, 0, (void *)160, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B17E0
struct {
    char m0[4];
    void *m1[9];
} D_002B17E0 = {
    "\011",
    {(void *)0x2092, (void *)176, 0, (void *)176, 0, (void *)176, 0, (void *)0xffff0000, (void *)PemitbEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B1808
void *D_002B1808[10] = {(void *)0x101c, (void *)0x104, (void *)0xffff0000, (void *)GetEmitterRipt, 0, 0, (void *)0xffff0000, (void *)SetEmitterRipt, 0, 0};

// data-ok: retail's bytes at 0X2B1830
void *D_002B1830[10] = {(void *)0x101d, (void *)0x2082, (void *)4, 0, 0, 0, (void *)4, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter};

// data-ok: retail's bytes at 0X2B1858
void *D_002B1858[10] = {(void *)6, (void *)0x2082, (void *)8, 0, 0, 0, (void *)8, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter};

// data-ok: retail's bytes at 0X2B1880
void *D_002B1880[10] = {(void *)6, (void *)0x2082, (void *)12, 0, 0, 0, (void *)12, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter};

// data-ok: retail's bytes at 0X2B18A8
void *D_002B18A8[10] = {(void *)6, (void *)0x2082, (void *)16, 0, 0, 0, (void *)16, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter};

// data-ok: retail's bytes at 0X2B18D0
void *D_002B18D0[10] = {(void *)1, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter};

// data-ok: retail's bytes at 0X2B18F8
struct {
    char m0[4];
    void *m1[9];
} D_002B18F8 = {
    "\012",
    {(void *)0x2092, (void *)24, 0, (void *)24, 0, (void *)24, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B1920
struct {
    char m0[4];
    void *m1[9];
} D_002B1920 = {
    "\011",
    {(void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitripEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B1948
void *D_002B1948[10] = {(void *)6, (void *)0x2082, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitripEnsureEmitterRipt2};

// data-ok: retail's bytes at 0X2B1970
void *D_002B1970[10] = {(void *)1, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PvEmitripEnsureEmitterRipt2};

// data-ok: retail's bytes at 0X2B1998
void *D_002B1998[10] = {0, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitripEnsureEmitterRipt3};

// data-ok: retail's bytes at 0X2B19C0
void *D_002B19C0[10] = {(void *)1, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitripEnsureEmitterRipt8};

// data-ok: retail's bytes at 0X2B19E8
void *D_002B19E8[10] = {(void *)1, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PvEmitripEnsureEmitterRipt8};

// data-ok: retail's bytes at 0X2B1A10
void *D_002B1A10[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PvEmitripEnsureEmitterRipt8};

// data-ok: retail's bytes at 0X2B1A38
void *D_002B1A38[10] = {(void *)0x101f, (void *)0x124, (void *)0xffff0000, (void *)GetEmitterBlipmk, (void *)0xffff0000, (void *)SetEmitterBlipmk, (void *)0xffff0000, (void *)SetEmitterBlipmk, 0, 0};

// data-ok: retail's bytes at 0X2B1A60
void *D_002B1A60[10] = {(void *)0x101e, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PemitblipEnsureEmitter};

// data-ok: retail's bytes at 0X2B1A88
void *D_002B1A88[10] = {0, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PemitblipEnsureEmitter};

// data-ok: retail's bytes at 0X2B1AB0
void *D_002B1AB0[10] = {(void *)6, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PemitblipEnsureEmitter};

// data-ok: retail's bytes at 0X2B1AD8
void *D_002B1AD8[10] = {(void *)6, (void *)0x2082, (void *)20, 0, 0, 0, (void *)20, 0, (void *)0xffff0000, (void *)PemitblipEnsureEmitter};

// data-ok: retail's bytes at 0X2B1B00
void *D_002B1B00[10] = {(void *)1, (void *)0x2092, (void *)24, 0, (void *)24, 0, (void *)24, 0, (void *)0xffff0000, (void *)PemitblipEnsureEmitter};

// data-ok: retail's bytes at 0X2B1B28
struct {
    char m0[4];
    void *m1[9];
} D_002B1B28 = {
    "\011",
    {(void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitblipEnsureEmitter}
};

// data-ok: retail's bytes at 0X2B1B50
void *D_002B1B50[10] = {(void *)0x1020, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureEmitterBlipmk2};

// data-ok: retail's bytes at 0X2B1B78
void *D_002B1B78[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureEmitterBlipmk2};

// data-ok: retail's bytes at 0X2B1BA0
struct {
    char m0[4];
    void *m1[9];
} D_002B1BA0 = {
    "\012",
    {(void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureEmitterBlipmk2}
};

// data-ok: retail's bytes at 0X2B1BC8
void *D_002B1BC8[10] = {(void *)1, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureEmitterBlipmk1};

// data-ok: retail's bytes at 0X2B1BF0
void *D_002B1BF0[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallSendEmptyMessage, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1C18
void *D_002B1C18[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallExplodeOvr, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1C40
void *D_002B1C40[10] = {(void *)0x1022, (void *)0x104, (void *)0xffff0000, (void *)GetSuvEmitok, 0, 0, (void *)0xffff0000, (void *)SetSuvSuvs, 0, 0};

// data-ok: retail's bytes at 0X2B1C68
void *D_002B1C68[10] = {(void *)2, (void *)0x2082, (void *)32, 0, 0, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitpointEnsureSuv};

// data-ok: retail's bytes at 0X2B1C90
void *D_002B1C90[10] = {(void *)2, (void *)0x2082, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PemitboxEnsureSuv};

// data-ok: retail's bytes at 0X2B1CB8
void *D_002B1CB8[10] = {(void *)2, (void *)0x2082, (void *)16, 0, 0, 0, (void *)16, 0, (void *)0xffff0000, (void *)PemitboxEnsureSuv};

// data-ok: retail's bytes at 0X2B1CE0
void *D_002B1CE0[10] = {(void *)6, (void *)0x2082, (void *)32, 0, 0, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitcurveEnsureSuv};

// data-ok: retail's bytes at 0X2B1D08
void *D_002B1D08[10] = {(void *)6, (void *)0x2082, (void *)32, 0, 0, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1D30
void *D_002B1D30[10] = {(void *)0x1023, (void *)0x2082, (void *)20, 0, 0, 0, (void *)20, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1D58
void *D_002B1D58[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1D80
void *D_002B1D80[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1DA8
void *D_002B1DA8[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1DD0
struct {
    char m0[4];
    void *m1[9];
} D_002B1DD0 = {
    "\012",
    {(void *)0x2092, (void *)36, 0, (void *)36, 0, (void *)36, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv}
};

// data-ok: retail's bytes at 0X2B1DF8
void *D_002B1DF8[10] = {(void *)0x1024, (void *)0x2092, (void *)24, 0, (void *)24, 0, (void *)24, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1E20
struct {
    char m0[4];
    void *m1[9];
} D_002B1E20 = {
    "\012",
    {(void *)0x2092, (void *)80, 0, (void *)80, 0, (void *)80, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv}
};

// data-ok: retail's bytes at 0X2B1E48
void *D_002B1E48[10] = {(void *)1, (void *)0x2092, (void *)92, 0, (void *)92, 0, (void *)92, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1E70
struct {
    char m0[4];
    void *m1[9];
} D_002B1E70 = {
    "\012",
    {(void *)0x2092, (void *)144, 0, (void *)144, 0, (void *)144, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv}
};

// data-ok: retail's bytes at 0X2B1E98
void *D_002B1E98[10] = {(void *)5, (void *)0x2092, (void *)132, 0, (void *)132, 0, (void *)132, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1EC0
void *D_002B1EC0[10] = {(void *)1, (void *)0x2092, (void *)136, 0, (void *)136, 0, (void *)136, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1EE8
struct {
    char m0[4];
    void *m1[9];
} D_002B1EE8 = {
    "\012",
    {(void *)0x2092, (void *)152, 0, (void *)152, 0, (void *)152, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv}
};

// data-ok: retail's bytes at 0X2B1F10
void *D_002B1F10[10] = {(void *)0x101c, (void *)0x104, (void *)0xffff0000, (void *)GetSuvRipt, 0, 0, (void *)0xffff0000, (void *)SetSuvRipt, 0, 0};

// data-ok: retail's bytes at 0X2B1F38
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B1F38 = {
    "\012",
    {146, 244, 0, 244, 0, 244, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B1F60
unsigned int D_002B1F60[10] = {0, 146, 252, 0, 252, 0, 252, 0, 0, 0};

// data-ok: retail's bytes at 0X2B1F88
void *D_002B1F88[10] = {(void *)0x1021, (void *)0x104, (void *)0xffff0000, (void *)GetSuvEmitpk, 0, 0, (void *)0xffff0000, (void *)SetSuvSuvgk, 0, 0};

// data-ok: retail's bytes at 0X2B1FB0
void *D_002B1FB0[10] = {(void *)2, (void *)0x2092, (void *)96, 0, (void *)96, 0, (void *)96, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B1FD8
void *D_002B1FD8[10] = {(void *)1, (void *)0x2092, (void *)88, 0, (void *)88, 0, (void *)88, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B2000
void *D_002B2000[10] = {(void *)1, (void *)0x2092, (void *)128, 0, (void *)128, 0, (void *)128, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B2028
void *D_002B2028[10] = {(void *)2, (void *)0x2092, (void *)112, 0, (void *)112, 0, (void *)112, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B2050
void *D_002B2050[10] = {(void *)1, (void *)0x2092, (void *)140, 0, (void *)140, 0, (void *)140, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv};

// data-ok: retail's bytes at 0X2B2078
struct {
    char m0[4];
    void *m1[9];
} D_002B2078 = {
    "\012",
    {(void *)0x2092, (void *)160, 0, (void *)160, 0, (void *)160, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv}
};

// data-ok: retail's bytes at 0X2B20A0
struct {
    char m0[4];
    void *m1[9];
} D_002B20A0 = {
    "\011",
    {(void *)0x2092, (void *)176, 0, (void *)176, 0, (void *)176, 0, (void *)0xffff0000, (void *)PemitbEnsureSuv}
};

// data-ok: retail's bytes at 0X2B20C8
void *D_002B20C8[10] = {(void *)0x101d, (void *)0x2082, (void *)4, 0, 0, 0, (void *)4, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv};

// data-ok: retail's bytes at 0X2B20F0
void *D_002B20F0[10] = {(void *)6, (void *)0x2082, (void *)8, 0, 0, 0, (void *)8, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv};

// data-ok: retail's bytes at 0X2B2118
void *D_002B2118[10] = {(void *)6, (void *)0x2082, (void *)12, 0, 0, 0, (void *)12, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv};

// data-ok: retail's bytes at 0X2B2140
void *D_002B2140[10] = {(void *)6, (void *)0x2082, (void *)16, 0, 0, 0, (void *)16, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv};

// data-ok: retail's bytes at 0X2B2168
void *D_002B2168[10] = {(void *)1, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv};

// data-ok: retail's bytes at 0X2B2190
struct {
    char m0[4];
    void *m1[9];
} D_002B2190 = {
    "\012",
    {(void *)0x2092, (void *)24, 0, (void *)24, 0, (void *)24, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv}
};

// data-ok: retail's bytes at 0X2B21B8
struct {
    char m0[4];
    void *m1[9];
} D_002B21B8 = {
    "\011",
    {(void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitripEnsureSuv}
};

// data-ok: retail's bytes at 0X2B21E0
void *D_002B21E0[10] = {(void *)6, (void *)0x2082, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitripEnsureSuvRipt2};

// data-ok: retail's bytes at 0X2B2208
void *D_002B2208[10] = {(void *)1, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PvEmitripEnsureSuvRipt2};

// data-ok: retail's bytes at 0X2B2230
void *D_002B2230[10] = {0, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitripEnsureSuvRipt3};

// data-ok: retail's bytes at 0X2B2258
void *D_002B2258[10] = {(void *)1, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitripEnsureSuvRipt8};

// data-ok: retail's bytes at 0X2B2280
void *D_002B2280[10] = {(void *)1, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PvEmitripEnsureSuvRipt8};

// data-ok: retail's bytes at 0X2B22A8
void *D_002B22A8[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PvEmitripEnsureSuvRipt8};

// data-ok: retail's bytes at 0X2B22D0
void *D_002B22D0[10] = {(void *)0x101f, (void *)0x124, (void *)0xffff0000, (void *)GetSuvBlipmk, (void *)0xffff0000, (void *)SetSuvBlipmk, (void *)0xffff0000, (void *)SetSuvBlipmk, 0, 0};

// data-ok: retail's bytes at 0X2B22F8
void *D_002B22F8[10] = {(void *)0x101e, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PemitblipEnsureSuv};

// data-ok: retail's bytes at 0X2B2320
void *D_002B2320[10] = {0, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PemitblipEnsureSuv};

// data-ok: retail's bytes at 0X2B2348
void *D_002B2348[10] = {(void *)6, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PemitblipEnsureSuv};

// data-ok: retail's bytes at 0X2B2370
void *D_002B2370[10] = {(void *)6, (void *)0x2082, (void *)20, 0, 0, 0, (void *)20, 0, (void *)0xffff0000, (void *)PemitblipEnsureSuv};

// data-ok: retail's bytes at 0X2B2398
void *D_002B2398[10] = {(void *)1, (void *)0x2092, (void *)24, 0, (void *)24, 0, (void *)24, 0, (void *)0xffff0000, (void *)PemitblipEnsureSuv};

// data-ok: retail's bytes at 0X2B23C0
struct {
    char m0[4];
    void *m1[9];
} D_002B23C0 = {
    "\011",
    {(void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)PemitblipEnsureSuv}
};

// data-ok: retail's bytes at 0X2B23E8
void *D_002B23E8[10] = {(void *)0x1020, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureSuvBlipmk2};

// data-ok: retail's bytes at 0X2B2410
void *D_002B2410[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureSuvBlipmk2};

// data-ok: retail's bytes at 0X2B2438
struct {
    char m0[4];
    void *m1[9];
} D_002B2438 = {
    "\012",
    {(void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureSuvBlipmk2}
};

// data-ok: retail's bytes at 0X2B2460
void *D_002B2460[10] = {(void *)1, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PvEmitblipEnsureSuvBlipmk1};

// data-ok: retail's bytes at 0X2B2488
void *D_002B2488[10] = {(void *)14, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)GetOrCreateSoundParams};

// data-ok: retail's bytes at 0X2B24B0
void *D_002B24B0[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)GetOrCreateSoundParams};

// data-ok: retail's bytes at 0X2B24D8
void *D_002B24D8[10] = {(void *)1, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)GetOrCreateSoundParams};

// data-ok: retail's bytes at 0X2B2500
void *D_002B2500[10] = {(void *)1, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)GetOrCreateSoundParams};

// data-ok: retail's bytes at 0X2B2528
void *D_002B2528[10] = {(void *)1, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)GetOrCreateSoundParams};

// data-ok: retail's bytes at 0X2B2550
void *D_002B2550[10] = {(void *)18, (void *)1, 0, 0, (void *)func_00105CD0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2578
void *D_002B2578[10] = {(void *)18, (void *)0x401, (void *)bevy_classes_c2cf880_105d58, 0, (void *)bevy_classes_c2cf880_105d58, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B25A0
void *D_002B25A0[10] = {(void *)18, (void *)0x401, (void *)func_00105DE0, 0, (void *)func_00105DE0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B25C8
void *D_002B25C8[10] = {(void *)18, (void *)0x401, (void *)func_00105E70, 0, (void *)func_00105E70, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B25F0
void *D_002B25F0[10] = {(void *)18, (void *)0x401, (void *)func_00105F00, 0, (void *)func_00105F00, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2618
void *D_002B2618[10] = {(void *)18, (void *)0x401, (void *)func_00105F88, 0, (void *)func_00105F88, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2640
void *D_002B2640[10] = {(void *)18, (void *)0x401, (void *)RefCallAddScriptPause, 0, (void *)RefCallAddScriptPause, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2668
void *D_002B2668[10] = {(void *)18, (void *)0x401, (void *)func_00106098, 0, (void *)func_00106098, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2690
void *D_002B2690[10] = {(void *)18, (void *)0x401, (void *)RefCallAddScriptGoto, 0, (void *)RefCallAddScriptGoto, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B26B8
void *D_002B26B8[10] = {(void *)18, (void *)0x401, (void *)RefCallAddScriptAseg, 0, (void *)RefCallAddScriptAseg, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B26E0
void *D_002B26E0[10] = {(void *)18, (void *)0x401, (void *)RefCallAddScriptLabel, 0, (void *)RefCallAddScriptLabel, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2708
void *D_002B2708[10] = {(void *)18, (void *)0x401, (void *)RefCallAddScriptJump, 0, (void *)RefCallAddScriptJump, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2730
void *D_002B2730[10] = {(void *)18, (void *)0x401, (void *)func_001063A0, 0, (void *)func_001063A0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2758
void *D_002B2758[10] = {(void *)18, (void *)0x401, (void *)func_00106448, 0, (void *)func_00106448, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2780
void *D_002B2780[10] = {(void *)18, (void *)0x401, (void *)func_001064C0, 0, (void *)func_001064C0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B27A8
unsigned int D_002B27A8[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B27D0
unsigned int D_002B27D0[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B27F8
void *D_002B27F8[10] = {(void *)18, (void *)0x401, (void *)func_00106538, 0, (void *)func_00106538, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2820
void *D_002B2820[10] = {(void *)18, (void *)0x401, (void *)func_001065E0, 0, (void *)func_001065E0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2848
void *D_002B2848[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartJsg, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2870
void *D_002B2870[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallStartJsgFocus, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2898
void *D_002B2898[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStopJsg, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B28C0
void *D_002B28C0[10] = {0, (void *)4, (void *)0xffff0000, (void *)FIsJsgActive, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B28E8
void *D_002B28E8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallAddSeqSignal, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2910
void *D_002B2910[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallClearSeqSignal, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2938
void *D_002B2938[10] = {0, (void *)1, 0, 0, (void *)RefCallFSeqSignal, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2960
unsigned int D_002B2960[10] = {0x2002, 2, 108, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2988
void *D_002B2988[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallClearSignals, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B29B0
void *D_002B29B0[10] = {(void *)5, (void *)0x102, (void *)88, 0, 0, 0, (void *)0xffff0000, (void *)func_001E01C8, 0, 0};

// data-ok: retail's bytes at 0X2B29D8
void *D_002B29D8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallClearJsg, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2A00
void *D_002B2A00[10] = {(void *)0x2002, (void *)36, (void *)0xffff0000, (void *)func_001E0128, (void *)0xffff0000, (void *)func_001E0158, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2A28
void *D_002B2A28[10] = {(void *)18, (void *)0x401, (void *)RefCallAddJsgContext, 0, (void *)RefCallAddJsgContext, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2A50
void *D_002B2A50[10] = {(void *)18, (void *)0x401, (void *)RefCallEndThread, 0, (void *)RefCallEndThread, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2A78
void *D_002B2A78[10] = {(void *)18, (void *)0x401, (void *)RefCallDestroyThread, 0, (void *)RefCallDestroyThread, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2AA0
void *D_002B2AA0[10] = {(void *)18, (void *)0x401, (void *)RefCallSync, 0, (void *)RefCallSync, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2AC8
void *D_002B2AC8[10] = {(void *)18, (void *)0x401, (void *)RefCallWait, 0, (void *)RefCallWait, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2AF0
void *D_002B2AF0[10] = {(void *)18, (void *)0x401, (void *)RefCallSignalSequence, 0, (void *)RefCallSignalSequence, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2B18
void *D_002B2B18[10] = {(void *)18, (void *)0x401, (void *)RefCallUntriggerSequence, 0, (void *)RefCallUntriggerSequence, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2B40
void *D_002B2B40[10] = {(void *)18, (void *)0x401, (void *)RefCallSetPlayer, 0, (void *)RefCallSetPlayer, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2B68
void *D_002B2B68[10] = {(void *)18, (void *)0x401, (void *)RefCallSetActor, 0, (void *)RefCallSetActor, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2B90
void *D_002B2B90[10] = {(void *)18, (void *)0x401, (void *)RefCallCallSplice, 0, (void *)RefCallCallSplice, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2BB8
void *D_002B2BB8[10] = {(void *)18, (void *)0x401, (void *)RefCallCallAnimation, 0, (void *)RefCallCallAnimation, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2BE0
void *D_002B2BE0[10] = {(void *)18, (void *)0x401, (void *)RefCallCallSequence, 0, (void *)RefCallCallSequence, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2C08
void *D_002B2C08[10] = {(void *)18, (void *)0x401, (void *)RefCallSetContext, 0, (void *)RefCallSetContext, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2C30
void *D_002B2C30[10] = {(void *)18, (void *)0x401, (void *)RefCallSetSmGoal, 0, (void *)RefCallSetSmGoal, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2C58
void *D_002B2C58[10] = {(void *)18, (void *)0x401, (void *)RefCallShowSwf, 0, (void *)RefCallShowSwf, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2C80
void *D_002B2C80[10] = {(void *)18, (void *)0x401, (void *)RefCallHideSwf, 0, (void *)RefCallHideSwf, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2CA8
void *D_002B2CA8[10] = {(void *)18, (void *)0x401, (void *)RefCallSetClockSpeed, 0, (void *)RefCallSetClockSpeed, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2CD0
void *D_002B2CD0[10] = {(void *)18, (void *)0x401, (void *)RefCallAddTaskRequest, 0, (void *)RefCallAddTaskRequest, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2CF8
void *D_002B2CF8[10] = {(void *)18, (void *)0x401, (void *)RefCallHandsOff, 0, (void *)RefCallHandsOff, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2D20
void *D_002B2D20[10] = {(void *)18, (void *)0x401, (void *)RefCallLabel, 0, (void *)RefCallLabel, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2D48
void *D_002B2D48[10] = {(void *)18, (void *)0x401, (void *)RefCallSeek, 0, (void *)RefCallSeek, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2D70
void *D_002B2D70[10] = {(void *)18, (void *)0x401, (void *)func_00107728, 0, (void *)func_00107728, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2D98
void *D_002B2D98[10] = {(void *)18, (void *)0x401, (void *)RefCallCut, 0, (void *)RefCallCut, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2DC0
void *D_002B2DC0[10] = {(void *)18, (void *)0x401, (void *)RefCallCutCamera, 0, (void *)RefCallCutCamera, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2DE8
void *D_002B2DE8[10] = {(void *)18, (void *)0x401, (void *)RefCallSetTunnel, 0, (void *)RefCallSetTunnel, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2E10
void *D_002B2E10[10] = {(void *)18, (void *)0x401, (void *)RefCallSetFocus, 0, (void *)RefCallSetFocus, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2E38
void *D_002B2E38[10] = {(void *)18, (void *)0x401, (void *)RefCallClimb, 0, (void *)RefCallClimb, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2E60
void *D_002B2E60[10] = {(void *)18, (void *)0x401, (void *)RefCallUnhide, 0, (void *)RefCallUnhide, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2E88
void *D_002B2E88[10] = {(void *)18, (void *)0x401, (void *)RefCallDamage, 0, (void *)RefCallDamage, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2EB0
void *D_002B2EB0[10] = {(void *)18, (void *)0x401, (void *)RefCallReach, 0, (void *)RefCallReach, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2ED8
void *D_002B2ED8[10] = {(void *)18, (void *)0x401, (void *)RefCallToss, 0, (void *)RefCallToss, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2F00
void *D_002B2F00[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent1F, 0, (void *)RefAddJsgEvent1F, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2F28
void *D_002B2F28[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent20, 0, (void *)RefAddJsgEvent20, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2F50
void *D_002B2F50[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent21, 0, (void *)RefAddJsgEvent21, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2F78
void *D_002B2F78[10] = {(void *)18, (void *)0x401, (void *)RefCallCatch, 0, (void *)RefCallCatch, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2FA0
void *D_002B2FA0[10] = {(void *)18, (void *)0x401, (void *)RefCallPause, 0, (void *)RefCallPause, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2FC8
void *D_002B2FC8[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent24_Flag, 0, (void *)RefAddJsgEvent24_Flag, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B2FF0
void *D_002B2FF0[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent24_NoFlag, 0, (void *)RefAddJsgEvent24_NoFlag, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3018
void *D_002B3018[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent25, 0, (void *)RefAddJsgEvent25, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3040
void *D_002B3040[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent26, 0, (void *)RefAddJsgEvent26, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3068
void *D_002B3068[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent27, 0, (void *)RefAddJsgEvent27, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3090
void *D_002B3090[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent28, 0, (void *)RefAddJsgEvent28, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B30B8
void *D_002B30B8[10] = {(void *)18, (void *)0x401, (void *)RefCallCrawl, 0, (void *)RefCallCrawl, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B30E0
void *D_002B30E0[10] = {(void *)18, (void *)0x401, (void *)RefCallJump, 0, (void *)RefCallJump, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3108
void *D_002B3108[10] = {(void *)18, (void *)0x401, (void *)RefAddJsgEvent2B, 0, (void *)RefAddJsgEvent2B, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3130
void *D_002B3130[10] = {(void *)18, (void *)0x401, (void *)RefCallAddObject, 0, (void *)RefCallAddObject, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3158
void *D_002B3158[10] = {(void *)18, (void *)0x401, (void *)RefCallRemoveObject, 0, (void *)RefCallRemoveObject, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3180
void *D_002B3180[10] = {(void *)18, (void *)0x401, (void *)RefCallAddGeom, 0, (void *)RefCallAddGeom, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B31A8
void *D_002B31A8[10] = {(void *)18, (void *)0x401, (void *)RefCallRemoveGeom, 0, (void *)RefCallRemoveGeom, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B31D0
void *D_002B31D0[10] = {(void *)18, (void *)0x401, (void *)RefCallAddPhys, 0, (void *)RefCallAddPhys, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B31F8
void *D_002B31F8[10] = {(void *)18, (void *)0x401, (void *)RefCallRemovePhys, 0, (void *)RefCallRemovePhys, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3220
void *D_002B3220[10] = {(void *)18, (void *)0x401, (void *)RefCallJolt, 0, (void *)RefCallJolt, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3248
void *D_002B3248[10] = {(void *)18, (void *)0x401, (void *)RefCallRumble, 0, (void *)RefCallRumble, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3270
void *D_002B3270[10] = {(void *)18, (void *)0x401, (void *)RefCallExplode, 0, (void *)RefCallExplode, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3298
void *D_002B3298[10] = {(void *)18, (void *)0x401, (void *)RefCallSetEyes, 0, (void *)RefCallSetEyes, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B32C0
void *D_002B32C0[10] = {(void *)18, (void *)0x401, (void *)RefCallSoundEffect, 0, (void *)RefCallSoundEffect, 0, (void *)7, 0, 0, 0};

// data-ok: retail's bytes at 0X2B32E8
void *D_002B32E8[10] = {(void *)18, (void *)0x401, (void *)RefCallStopSoundEffect, 0, (void *)RefCallStopSoundEffect, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3310
void *D_002B3310[10] = {(void *)18, (void *)0x401, (void *)RefCallConfrontCamera, 0, (void *)RefCallConfrontCamera, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3338
void *D_002B3338[10] = {(void *)18, (void *)0x401, (void *)RefCallEndConfrontCamera, 0, (void *)RefCallEndConfrontCamera, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3360
void *D_002B3360[10] = {(void *)18, (void *)0x401, (void *)RefCallRevokeConfrontCamera, 0, (void *)RefCallRevokeConfrontCamera, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3388
void *D_002B3388[10] = {(void *)18, (void *)0x401, (void *)RefCallShowBinoc, 0, (void *)RefCallShowBinoc, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B33B0
void *D_002B33B0[10] = {(void *)18, (void *)0x401, (void *)RefCallHideBinoc, 0, (void *)RefCallHideBinoc, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B33D8
void *D_002B33D8[10] = {(void *)18, (void *)0x401, (void *)RefCallBinocAnchor, 0, (void *)RefCallBinocAnchor, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3400
void *D_002B3400[10] = {(void *)18, (void *)0x401, (void *)RefCallBinocFocus, 0, (void *)RefCallBinocFocus, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3428
void *D_002B3428[10] = {(void *)18, (void *)0x401, (void *)RefCallBinocPos, 0, (void *)RefCallBinocPos, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3450
void *D_002B3450[10] = {(void *)18, (void *)0x401, (void *)RefCallBinocZoom, 0, (void *)RefCallBinocZoom, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3478
void *D_002B3478[10] = {(void *)18, (void *)0x401, (void *)RefCallBinocCut, 0, (void *)RefCallBinocCut, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B34A0
void *D_002B34A0[10] = {(void *)18, (void *)0x401, (void *)RefCallWaitForButton, 0, (void *)RefCallWaitForButton, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B34C8
void *D_002B34C8[10] = {(void *)18, (void *)0x401, (void *)RefCallAddJsgKind43, 0, (void *)RefCallAddJsgKind43, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B34F0
void *D_002B34F0[10] = {(void *)18, (void *)0x401, (void *)RefCallAddJsgKind44, 0, (void *)RefCallAddJsgKind44, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3518
void *D_002B3518[10] = {(void *)18, (void *)0x401, (void *)RefCallVoice, 0, (void *)RefCallVoice, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3540
void *D_002B3540[10] = {(void *)18, (void *)0x401, (void *)RefCallAddJsgKind46, 0, (void *)RefCallAddJsgKind46, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3568
void *D_002B3568[10] = {(void *)18, (void *)0x401, (void *)RefCallGesture, 0, (void *)RefCallGesture, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3590
void *D_002B3590[10] = {(void *)18, (void *)0x401, (void *)RefCallEndGesture, 0, (void *)RefCallEndGesture, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B35B8
void *D_002B35B8[10] = {(void *)18, (void *)0x401, (void *)RefCallSetDanceState, 0, (void *)RefCallSetDanceState, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B35E0
void *D_002B35E0[10] = {(void *)18, (void *)0x401, (void *)RefCallDanceMove, 0, (void *)RefCallDanceMove, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3608
void *D_002B3608[10] = {(void *)18, (void *)0x401, (void *)RefCallDanceInterlude, 0, (void *)RefCallDanceInterlude, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3630
void *D_002B3630[10] = {(void *)18, (void *)0x401, (void *)RefCallApplyMusic, 0, (void *)RefCallApplyMusic, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3658
void *D_002B3658[10] = {(void *)18, (void *)0x401, (void *)RefCallRetractMusic, 0, (void *)RefCallRetractMusic, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3680
void *D_002B3680[10] = {(void *)18, (void *)0x401, (void *)RefCallWaitForMusic, 0, (void *)RefCallWaitForMusic, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B36A8
void *D_002B36A8[10] = {(void *)18, (void *)0x401, (void *)RefCallLift, 0, (void *)RefCallLift, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B36D0
void *D_002B36D0[10] = {(void *)18, (void *)0x401, (void *)RefCallTakeOutBomb, 0, (void *)RefCallTakeOutBomb, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B36F8
void *D_002B36F8[10] = {(void *)18, (void *)0x401, (void *)RefCallDropBomb, 0, (void *)RefCallDropBomb, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3720
void *D_002B3720[10] = {(void *)18, (void *)0x401, (void *)RefCallWaitForVoice, 0, (void *)RefCallWaitForVoice, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3748
void *D_002B3748[10] = {(void *)18, (void *)0x401, (void *)RefCallShowBrief, 0, (void *)RefCallShowBrief, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3770
void *D_002B3770[10] = {(void *)18, (void *)0x401, (void *)RefCallHideBrief, 0, (void *)RefCallHideBrief, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3798
void *D_002B3798[10] = {(void *)18, (void *)0x401, (void *)RefCallPlayGuardScript, 0, (void *)RefCallPlayGuardScript, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B37C0
void *D_002B37C0[10] = {(void *)18, (void *)0x401, (void *)RefCallRetractGuardScript, 0, (void *)RefCallRetractGuardScript, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B37E8
void *D_002B37E8[10] = {(void *)18, (void *)0x401, (void *)RefCallAddSeqRecord57, 0, (void *)RefCallAddSeqRecord57, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3810
void *D_002B3810[10] = {(void *)18, (void *)0x401, (void *)RefCallAddSeqRecord58, 0, (void *)RefCallAddSeqRecord58, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3838
void *D_002B3838[10] = {(void *)18, (void *)0x401, (void *)RefCallAddSeqRecord59, 0, (void *)RefCallAddSeqRecord59, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3860
void *D_002B3860[10] = {(void *)18, (void *)0x401, (void *)RefCallAddSeqRecord5a, 0, (void *)RefCallAddSeqRecord5a, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3888
unsigned int D_002B3888[10] = {0x2002, 146, 0x420, 0, 0x420, 0, 0x420, 0, 0, 0};

// data-ok: retail's bytes at 0X2B38B0
unsigned int D_002B38B0[10] = {1, 146, 0x424, 0, 0x424, 0, 0x424, 0, 0, 0};

// data-ok: retail's bytes at 0X2B38D8
unsigned int D_002B38D8[10] = {1, 146, 0x103c, 0, 0x103c, 0, 0x103c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3900
unsigned int D_002B3900[10] = {2, 146, 0x3b0, 0, 0x3b0, 0, 0x3b0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3928
unsigned int D_002B3928[10] = {1, 146, 0x3c8, 0, 0x3c8, 0, 0x3c8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3950
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B3950 = {
    "\012",
    {146, 0x3cc, 0, 0x3cc, 0, 0x3cc, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B3978
unsigned int D_002B3978[10] = {1, 146, 0x3d4, 0, 0x3d4, 0, 0x3d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B39A0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B39A0 = {
    "\012",
    {146, 0x3d8, 0, 0x3d8, 0, 0x3d8, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B39C8
unsigned int D_002B39C8[10] = {0, 146, 0x10f0, 0, 0x10f0, 0, 0x10f0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B39F0
unsigned int D_002B39F0[10] = {5, 146, 0xdfc, 0, 0xdfc, 0, 0xdfc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3A18
void *D_002B3A18[10] = {(void *)5, (void *)36, (void *)0xffff0000, (void *)GetJtHealth, (void *)0xffff0000, (void *)SetJtHealth, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3A40
unsigned int D_002B3A40[10] = {5, 146, 0x1300, 0, 0x1300, 0, 0x1300, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3A68
void *D_002B3A68[10] = {(void *)5, (void *)36, (void *)0xffff0000, (void *)GetJtPower, (void *)0xffff0000, (void *)SetJtPower, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3A90
void *D_002B3A90[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallLaunchJtToTarget, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3AB8
void *D_002B3AB8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetJtAttach5, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3AE0
void *D_002B3AE0[10] = {0, (void *)1, 0, 0, (void *)RefCallFCanJtThrowCarry, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3B08
void *D_002B3B08[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetJtScriptGoal, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3B30
void *D_002B3B30[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartJtCarry, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3B58
void *D_002B3B58[10] = {0, (void *)1, 0, 0, (void *)func_0010AA90, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3B80
void *D_002B3B80[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetJtAttach9, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3BA8
void *D_002B3BA8[10] = {0, (void *)1, 0, 0, (void *)func_0010AB88, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3BD0
void *D_002B3BD0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetJtCarryTarget, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3BF8
void *D_002B3BF8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallPutDownJtCarry, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3C20
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B3C20 = {
    "0 ",
    {2, 0x9a0, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B3C48
void *D_002B3C48[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetJtAttachC_1424e0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3C70
void *D_002B3C70[10] = {0, (void *)1, 0, 0, (void *)func_0010ADB8, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3C98
void *D_002B3C98[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSetJtLookLimits, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3CC0
void *D_002B3CC0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSetJtLookTargetHeld, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3CE8
void *D_002B3CE8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefReleaseJtLookHold, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3D10
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B3D10 = {
    "\012",
    {146, 0x1138, 0, 0x1138, 0, 0x1138, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B3D38
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B3D38 = {
    "\012",
    {146, 0x1140, 0, 0x1140, 0, 0x1140, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B3D60
unsigned int D_002B3D60[10] = {0, 18, 0x1104, 0, 0x1104, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3D88
unsigned int D_002B3D88[10] = {2, 18, 0x1110, 0, 0x1110, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3DB0
void *D_002B3DB0[10] = {(void *)18, (void *)1, 0, 0, (void *)bevy_game_methods_cls_10b028, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3DD8
unsigned int D_002B3DD8[10] = {0x1057, 4, 0x5a0000, 12, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3E00
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B3E00 = {
    "g ",
    {2, 0x11a8, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B3E28
void *D_002B3E28[10] = {(void *)18, (void *)1, 0, 0, (void *)RefGiveJtLoot, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3E50
void *D_002B3E50[10] = {(void *)18, (void *)1, 0, 0, (void *)RefDropJtLoot, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3E78
void *D_002B3E78[10] = {(void *)18, (void *)1, 0, 0, (void *)RefDeliverJtLoot, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3EA0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B3EA0 = {
    "8 ",
    {2, 0x10dc, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B3EC8
unsigned int D_002B3EC8[10] = {0x1053, 2, 0x10e4, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3EF0
unsigned int D_002B3EF0[10] = {0, 146, 0x11ac, 0, 0x11ac, 0, 0x11ac, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3F18
void *D_002B3F18[10] = {0, (void *)4, (void *)0xffff0000, (void *)bevy_player_p4_144068, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3F40
void *D_002B3F40[10] = {(void *)18, (void *)0x401, (void *)RefCallSetJtCarryLaunch, 0, (void *)RefCallSetJtCarryLaunch, 0, (void *)7, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3F68
unsigned int D_002B3F68[10] = {0, 146, 0x12f0, 0, 0x12f0, 0, 0x12f0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3F90
void *D_002B3F90[10] = {0, (void *)4, (void *)0xffff0000, (void *)bevy_player_p15_binoc_active, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3FB8
void *D_002B3FB8[10] = {0, (void *)4, (void *)0xffff0000, (void *)func_001443E8, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B3FE0
void *D_002B3FE0[10] = {0, (void *)4, (void *)0xffff0000, (void *)func_001443F8, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4008
void *D_002B4008[10] = {0, (void *)4, (void *)0xffff0000, (void *)func_00144408, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4030
void *D_002B4030[10] = {(void *)18, (void *)0x401, (void *)RefSetJtPipeHandFoot, 0, (void *)RefSetJtPipeHandFoot, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4058
void *D_002B4058[10] = {(void *)18, (void *)1, 0, 0, (void *)RefEquipJtGadget, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4080
void *D_002B4080[10] = {(void *)5, (void *)1, 0, 0, (void *)RefIslotJtGadget, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B40A8
void *D_002B40A8[10] = {(void *)18, (void *)1, 0, 0, (void *)func_0010B510, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B40D0
void *D_002B40D0[10] = {(void *)18, (void *)1, 0, 0, (void *)func_0010B598, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B40F8
void *D_002B40F8[10] = {(void *)18, (void *)0x401, (void *)func_0010B618, 0, (void *)func_0010B618, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4120
void *D_002B4120[10] = {(void *)18, (void *)0x401, (void *)RefSetJtRideOffset, 0, (void *)RefSetJtRideOffset, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4148
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B4148 = {
    "0 ",
    {2, 0x1bcc, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B4170
unsigned int D_002B4170[10] = {0x105c, 146, 0x16d8, 0, 0x16d8, 0, 0x16d8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4198
unsigned int D_002B4198[10] = {0, 146, 0x1818, 0, 0x1818, 0, 0x1818, 0, 0, 0};

// data-ok: retail's bytes at 0X2B41C0
unsigned int D_002B41C0[10] = {0, 146, 0x181c, 0, 0x181c, 0, 0x181c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B41E8
unsigned int D_002B41E8[10] = {0x1049, 146, 0x1870, 0, 0x1870, 0, 0x1870, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4210
void *D_002B4210[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)func_0010B760, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4238
unsigned int D_002B4238[10] = {6, 146, 0x150, 0, 0x150, 0, 0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4260
unsigned int D_002B4260[10] = {6, 146, 0x154, 0, 0x154, 0, 0x154, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4288
unsigned int D_002B4288[10] = {1, 146, 0x15c, 0, 0x15c, 0, 0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B42B0
unsigned int D_002B42B0[10] = {0, 146, 0x130, 0, 0x130, 0, 0x130, 0, 0, 0};

// data-ok: retail's bytes at 0X2B42D8
unsigned int D_002B42D8[10] = {0, 146, 0x134, 0, 0x134, 0, 0x134, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4300
unsigned int D_002B4300[10] = {0, 146, 0x138, 0, 0x138, 0, 0x138, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4328
unsigned int D_002B4328[10] = {1, 146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4350
void *D_002B4350[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefWarpStart, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4378
void *D_002B4378[10] = {(void *)0x1033, (void *)34, (void *)0x13c, 0, (void *)0xffff0000, (void *)Warp_SetState, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B43A0
void *D_002B43A0[10] = {(void *)18, (void *)0x400, (void *)func_0010B850, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B43C8
void *D_002B43C8[10] = {(void *)15, (void *)4, (void *)0xffff0000, (void *)GetWarpIrow, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B43F0
void *D_002B43F0[10] = {(void *)18, (void *)0x400, (void *)func_0010B8F8, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4418
void *D_002B4418[10] = {(void *)18, (void *)0x400, (void *)func_0010B970, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4440
void *D_002B4440[10] = {(void *)18, (void *)0x400, (void *)RefCallAddBrkTouchClass, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4468
void *D_002B4468[10] = {(void *)18, (void *)0x400, (void *)RefCallSpawnAddRsmg, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4490
void *D_002B4490[10] = {(void *)18, (void *)0x400, (void *)RefCallSpawnAddTask, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B44B8
void *D_002B44B8[10] = {(void *)18, (void *)0x400, (void *)RefAddBrkTouchObject, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B44E0
unsigned int D_002B44E0[10] = {1, 146, 0x10c, 0, 0x10c, 0, 0x10c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4508
unsigned int D_002B4508[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4530
void *D_002B4530[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B4558
void *D_002B4558[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B4580
void *D_002B4580[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B45A8
void *D_002B45A8[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B45D0
void *D_002B45D0[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B45F8
void *D_002B45F8[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B4620
void *D_002B4620[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B4648
void *D_002B4648[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberAttachCyl};

// data-ok: retail's bytes at 0X2B4670
unsigned int D_002B4670[10] = {0x1031, 146, 0x1bc, 0, 0x1bc, 0, 0x1bc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4698
unsigned int D_002B4698[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B46C0
void *D_002B46C0[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B46E8
void *D_002B46E8[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B4710
void *D_002B4710[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B4738
void *D_002B4738[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B4760
void *D_002B4760[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B4788
void *D_002B4788[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B47B0
void *D_002B47B0[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B47D8
void *D_002B47D8[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberAttachCrv};

// data-ok: retail's bytes at 0X2B4800
unsigned int D_002B4800[10] = {0x102c, 146, 0x10c, 0, 0x10c, 0, 0x10c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4828
unsigned int D_002B4828[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4850
void *D_002B4850[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B4878
void *D_002B4878[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B48A0
void *D_002B48A0[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B48C8
void *D_002B48C8[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B48F0
void *D_002B48F0[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B4918
void *D_002B4918[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B4940
void *D_002B4940[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B4968
void *D_002B4968[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberAttachFlat};

// data-ok: retail's bytes at 0X2B4990
unsigned int D_002B4990[10] = {1, 146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B49B8
unsigned int D_002B49B8[10] = {5, 146, 0x188, 0, 0x188, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B49E0
unsigned int D_002B49E0[10] = {0, 146, 0x18c, 0, 0x18c, 0, 0x18c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4A08
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B4A08 = {
    "4 ",
    {2, 0x190, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B4A30
void *D_002B4A30[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4A58
void *D_002B4A58[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4A80
void *D_002B4A80[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4AA8
void *D_002B4AA8[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4AD0
void *D_002B4AD0[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4AF8
void *D_002B4AF8[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4B20
void *D_002B4B20[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4B48
void *D_002B4B48[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberHbsk};

// data-ok: retail's bytes at 0X2B4B70
unsigned int D_002B4B70[10] = {2, 146, 0x1c0, 0, 0x1c0, 0, 0x1c0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4B98
unsigned int D_002B4B98[10] = {14, 146, 0x1d0, 0, 0x1d0, 0, 0x1d0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4BC0
unsigned int D_002B4BC0[10] = {14, 146, 0x1d4, 0, 0x1d4, 0, 0x1d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4BE8
void *D_002B4BE8[10] = {0, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)func_001C3C08, (void *)0xffff0000, (void *)func_001C3C08, 0, 0};

// data-ok: retail's bytes at 0X2B4C10
void *D_002B4C10[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4C38
void *D_002B4C38[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4C60
void *D_002B4C60[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4C88
void *D_002B4C88[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4CB0
void *D_002B4CB0[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4CD8
void *D_002B4CD8[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4D00
void *D_002B4D00[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4D28
void *D_002B4D28[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberPipe};

// data-ok: retail's bytes at 0X2B4D50
void *D_002B4D50[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4D78
void *D_002B4D78[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4DA0
void *D_002B4DA0[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4DC8
void *D_002B4DC8[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4DF0
void *D_002B4DF0[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4E18
void *D_002B4E18[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4E40
void *D_002B4E40[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4E68
void *D_002B4E68[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)func_00259C10};

// data-ok: retail's bytes at 0X2B4E90
unsigned int D_002B4E90[10] = {0, 146, 0x1bc, 0, 0x1bc, 0, 0x1bc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4EB8
unsigned int D_002B4EB8[10] = {1, 146, 0x1c0, 0, 0x1c0, 0, 0x1c0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4EE0
unsigned int D_002B4EE0[10] = {1, 146, 0x1c4, 0, 0x1c4, 0, 0x1c4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4F08
unsigned int D_002B4F08[10] = {6, 146, 0x1c8, 0, 0x1c8, 0, 0x1c8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B4F30
void *D_002B4F30[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B4F58
void *D_002B4F58[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B4F80
void *D_002B4F80[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B4FA8
void *D_002B4FA8[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B4FD0
void *D_002B4FD0[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B4FF8
void *D_002B4FF8[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B5020
void *D_002B5020[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B5048
void *D_002B5048[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberCrv13};

// data-ok: retail's bytes at 0X2B5070
unsigned int D_002B5070[10] = {1, 146, 232, 0, 232, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5098
unsigned int D_002B5098[10] = {1, 146, 0x108, 0, 0x108, 0, 0x108, 0, 0, 0};

// data-ok: retail's bytes at 0X2B50C0
unsigned int D_002B50C0[10] = {0, 146, 0x10c, 0, 0x10c, 0, 0x10c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B50E8
unsigned int D_002B50E8[10] = {0x200f, 146, 0x110, 0, 0x110, 0, 0x110, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5110
unsigned int D_002B5110[10] = {0x201e, 146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5138
unsigned int D_002B5138[10] = {0x201e, 146, 0x174, 0, 0x174, 0, 0x174, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5160
unsigned int D_002B5160[10] = {5, 146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5188
unsigned int D_002B5188[10] = {0x1011, 146, 0x188, 0, 0x188, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B51B0
unsigned int D_002B51B0[10] = {2, 146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0};

// data-ok: retail's bytes at 0X2B51D8
unsigned int D_002B51D8[10] = {0, 146, 0x180, 0, 0x180, 0, 0x180, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5200
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5200 = {
    "0 ",
    {146, 0x178, 0, 0x178, 0, 0x178, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5228
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5228 = {
    "0 ",
    {146, 0x17c, 0, 0x17c, 0, 0x17c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5250
void *D_002B5250[10] = {0, (void *)1, 0, 0, (void *)RefCallFInvulnerable, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5278
unsigned int D_002B5278[10] = {0x102d, 4, 0x4e0000, 12, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B52A0
void *D_002B52A0[10] = {(void *)0x1037, (void *)36, (void *)0xffff0000, (void *)GetPoVjoyMode, (void *)0x500000, (void *)12, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B52C8
void *D_002B52C8[10] = {0, (void *)4, (void *)0xffff0000, (void *)FPoHasVjoyMode, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B52F0
void *D_002B52F0[10] = {0, (void *)4, (void *)0xffff0000, (void *)FIsPoSwFocusBase, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5318
void *D_002B5318[10] = {0, (void *)4, (void *)0xffff0000, (void *)FIsPoSwFocus, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5340
unsigned int D_002B5340[10] = {0x2089, 2, 0x150, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5368
unsigned int D_002B5368[10] = {0x103c, 146, 0x154, 0, 0x154, 0, 0x154, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5390
void *D_002B5390[10] = {(void *)0x200f, (void *)0x122, (void *)0x16c, 0, (void *)0xffff0000, (void *)SetPoCameraTn, (void *)0xffff0000, (void *)SetPoCameraTn, 0, 0};

// data-ok: retail's bytes at 0X2B53B8
unsigned int D_002B53B8[10] = {6, 130, 0x204, 0, 0, 0, 0x204, 0, 0, 0};

// data-ok: retail's bytes at 0X2B53E0
unsigned int D_002B53E0[10] = {6, 130, 0x20c, 0, 0, 0, 0x20c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5408
unsigned int D_002B5408[10] = {6, 130, 0x214, 0, 0, 0, 0x214, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5430
void *D_002B5430[10] = {(void *)18, (void *)0x400, (void *)func_0010BD10, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5458
unsigned int D_002B5458[10] = {6, 146, 0x15c, 0, 0x15c, 0, 0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5480
unsigned int D_002B5480[10] = {1, 146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0};

// data-ok: retail's bytes at 0X2B54A8
unsigned int D_002B54A8[10] = {0x1034, 34, 0x150, 0, 0x4d0000, 12, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B54D0
unsigned int D_002B54D0[10] = {0x1034, 146, 0x158, 0, 0x158, 0, 0x158, 0, 0, 0};

// data-ok: retail's bytes at 0X2B54F8
unsigned int D_002B54F8[10] = {1, 146, 0x21c, 0, 0x21c, 0, 0x21c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5520
unsigned int D_002B5520[10] = {0, 146, 0x1c8, 0, 0x1c8, 0, 0x1c8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5548
unsigned int D_002B5548[10] = {16, 146, 0x224, 0, 0x224, 0, 0x224, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5570
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5570 = {
    "\012",
    {146, 0x230, 0, 0x230, 0, 0x230, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5598
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5598 = {
    "\012",
    {146, 0x230, 0, 0x230, 0, 0x230, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B55C0
unsigned int D_002B55C0[10] = {5, 146, 0x23c, 0, 0x23c, 0, 0x23c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B55E8
unsigned int D_002B55E8[10] = {5, 146, 0x240, 0, 0x240, 0, 0x240, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5610
unsigned int D_002B5610[10] = {0x2085, 146, 0x230, 0, 0x230, 0, 0x230, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5638
void *D_002B5638[10] = {(void *)18, (void *)0x400, (void *)func_0010BDC8, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5660
void *D_002B5660[10] = {(void *)18, (void *)0x400, (void *)func_0010BE70, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5688
void *D_002B5688[10] = {(void *)18, (void *)0x400, (void *)func_0010BEE8, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B56B0
void *D_002B56B0[10] = {(void *)6, (void *)36, (void *)0xffff0000, (void *)IdCoinLootDef, (void *)0xffff0000, (void *)SelectCoinLootDef, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B56D8
void *D_002B56D8[10] = {(void *)6, (void *)0x2002, (void *)4, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_001C7B10};

// data-ok: retail's bytes at 0X2B5700
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5700 = {
    "\012",
    {146, 0x230, 0, 0x230, 0, 0x230, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5728
unsigned int D_002B5728[10] = {15, 146, 0x3c80, 0, 0x3c80, 0, 0x3c80, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5750
void *D_002B5750[10] = {(void *)2, (void *)162, (void *)0x3e10, 0, (void *)0xffff0000, (void *)SetSwFogHsv, (void *)0x3e10, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5778
void *D_002B5778[10] = {(void *)1, (void *)162, (void *)0x3e24, 0, (void *)0xffff0000, (void *)SetSwFogOpacity, (void *)0x3e24, 0, 0, 0};

// data-ok: retail's bytes at 0X2B57A0
void *D_002B57A0[10] = {(void *)1, (void *)162, (void *)0x3e20, 0, (void *)0xffff0000, (void *)SetSwFogBrightness, (void *)0x3e20, 0, 0, 0};

// data-ok: retail's bytes at 0X2B57C8
void *D_002B57C8[10] = {(void *)2, (void *)0x2092, (void *)0x3e70, 0, (void *)0x3e70, 0, (void *)0x3e70, 0, (void *)0xffff0000, (void *)func_00210978};

// data-ok: retail's bytes at 0X2B57F0
void *D_002B57F0[10] = {(void *)1, (void *)0x2092, (void *)0x3e64, 0, (void *)0x3e64, 0, (void *)0x3e64, 0, (void *)0xffff0000, (void *)func_00210978};

// data-ok: retail's bytes at 0X2B5818
void *D_002B5818[10] = {(void *)2, (void *)0x2092, (void *)0x3e80, 0, (void *)0x3e80, 0, (void *)0x3e80, 0, (void *)0xffff0000, (void *)func_00210978};

// data-ok: retail's bytes at 0X2B5840
void *D_002B5840[10] = {(void *)1, (void *)0x2092, (void *)0x3e68, 0, (void *)0x3e68, 0, (void *)0x3e68, 0, (void *)0xffff0000, (void *)func_00210978};

// data-ok: retail's bytes at 0X2B5868
void *D_002B5868[10] = {(void *)2, (void *)0x2092, (void *)0x3e90, 0, (void *)0x3e90, 0, (void *)0x3e90, 0, (void *)0xffff0000, (void *)func_00210978};

// data-ok: retail's bytes at 0X2B5890
void *D_002B5890[10] = {(void *)1, (void *)0x2092, (void *)0x3e6c, 0, (void *)0x3e6c, 0, (void *)0x3e6c, 0, (void *)0xffff0000, (void *)func_00210978};

// data-ok: retail's bytes at 0X2B58B8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B58B8 = {
    "\015",
    {146, 0x3e00, 0, 0x3e00, 0, 0x3e00, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B58E0
unsigned int D_002B58E0[10] = {0, 130, 0x3e38, 0, 0, 0, 0x3e38, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5908
unsigned int D_002B5908[10] = {0, 146, 0x3e3c, 0, 0x3e3c, 0, 0x3e3c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5930
struct {
    char m0[4];
    void *m1[9];
} D_002B5930 = {
    "2 ",
    {(void *)4, (void *)0xffff0000, (void *)PpoSwFocusBase, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5958
struct {
    char m0[4];
    void *m1[9];
} D_002B5958 = {
    "2 ",
    {(void *)4, (void *)0xffff0000, (void *)PpoSwFocus, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5980
struct {
    char m0[4];
    char m1[4];
    void *m2[8];
} D_002B5980 = {
    "2 ",
    "\042",
    {(void *)0x3f00, 0, (void *)0xffff0000, (void *)SetSwFocusOverride, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B59A8
struct {
    char m0[4];
    void *m1[9];
} D_002B59A8 = {
    "2 ",
    {(void *)1, 0, 0, (void *)func_0010BF70, 0, (void *)1, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B59D0
unsigned int D_002B59D0[10] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B59F8
struct {
    char m0[4];
    char m1[4];
    char m2[4];
    char m3[4];
    char m4[4];
    char m5[4];
    char m6[4];
    char m7[4];
    char m8[4];
    char m9[4];
} D_002B59F8 = {
    "\012",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    ""
};

// data-ok: retail's bytes at 0X2B5A20
void *D_002B5A20[10] = {(void *)0x2093, (void *)1, 0, 0, (void *)RefCallSpawnSwHitFx, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5A48
void *D_002B5A48[10] = {(void *)18, (void *)1, 0, 0, (void *)func_0010C0A8, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5A70
void *D_002B5A70[10] = {(void *)18, (void *)0x400, (void *)func_0010C120, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5A98
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5A98 = {
    "\011",
    {146, 0x45d0, 0, 0x45d0, 0, 0x45d0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5AC0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5AC0 = {
    "\012",
    {146, 0x45e0, 0, 0x45e0, 0, 0x45e0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5AE8
unsigned int D_002B5AE8[10] = {6, 18, 0x3c88, 0, 0x3c88, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5B10
unsigned int D_002B5B10[10] = {6, 18, 0x3c8c, 0, 0x3c8c, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5B38
void *D_002B5B38[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSetHandsOff, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5B60
void *D_002B5B60[10] = {(void *)18, (void *)1, 0, 0, (void *)RefClearHandsOff, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5B88
void *D_002B5B88[10] = {0, (void *)4, (void *)0xffff0000, (void *)FSwHandsOff, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5BB0
void *D_002B5BB0[10] = {(void *)18, (void *)1, 0, 0, (void *)func_0010C2E8, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5BD8
unsigned int D_002B5BD8[10] = {5, 2, 0x4768, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5C00
unsigned int D_002B5C00[10] = {5, 2, 0x4764, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5C28
void *D_002B5C28[10] = {(void *)18, (void *)0x400, (void *)RefAddWrCircleWarp, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5C50
void *D_002B5C50[10] = {(void *)18, (void *)0x400, (void *)RefAddWrBendWarp, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5C78
void *D_002B5C78[10] = {(void *)2, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave};

// data-ok: retail's bytes at 0X2B5CA0
void *D_002B5CA0[10] = {(void *)1, (void *)0x124, (void *)0xffff0000, (void *)GetOscillatorWavelength, (void *)0xffff0000, (void *)SetOscillatorWavelength, (void *)0xffff0000, (void *)SetOscillatorWavelength, 0, 0};

// data-ok: retail's bytes at 0X2B5CC8
void *D_002B5CC8[10] = {(void *)1, (void *)0x2092, (void *)104, 0, (void *)104, 0, (void *)104, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave};

// data-ok: retail's bytes at 0X2B5CF0
void *D_002B5CF0[10] = {(void *)1, (void *)0x2092, (void *)108, 0, (void *)108, 0, (void *)108, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave};

// data-ok: retail's bytes at 0X2B5D18
void *D_002B5D18[10] = {(void *)2, (void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave};

// data-ok: retail's bytes at 0X2B5D40
void *D_002B5D40[10] = {(void *)2, (void *)0x2092, (void *)64, 0, (void *)64, 0, (void *)64, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave};

// data-ok: retail's bytes at 0X2B5D68
struct {
    char m0[4];
    void *m1[9];
} D_002B5D68 = {
    "\012",
    {(void *)0x2092, (void *)48, 0, (void *)48, 0, (void *)48, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave}
};

// data-ok: retail's bytes at 0X2B5D90
struct {
    char m0[4];
    void *m1[9];
} D_002B5D90 = {
    "\012",
    {(void *)0x2092, (void *)80, 0, (void *)80, 0, (void *)80, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWave}
};

// data-ok: retail's bytes at 0X2B5DB8
void *D_002B5DB8[10] = {(void *)2, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWobble};

// data-ok: retail's bytes at 0X2B5DE0
struct {
    char m0[4];
    void *m1[9];
} D_002B5DE0 = {
    "\012",
    {(void *)0x2092, (void *)48, 0, (void *)48, 0, (void *)48, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWobble}
};

// data-ok: retail's bytes at 0X2B5E08
void *D_002B5E08[10] = {(void *)1, (void *)0x2092, (void *)56, 0, (void *)56, 0, (void *)56, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWobble};

// data-ok: retail's bytes at 0X2B5E30
void *D_002B5E30[10] = {(void *)18, (void *)0x400, (void *)RefAddWrBendNoise, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5E58
void *D_002B5E58[10] = {(void *)2, (void *)0x2092, (void *)32, 0, (void *)32, 0, (void *)32, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWobble};

// data-ok: retail's bytes at 0X2B5E80
struct {
    char m0[4];
    void *m1[9];
} D_002B5E80 = {
    "\012",
    {(void *)0x2092, (void *)128, 0, (void *)128, 0, (void *)128, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWobble}
};

// data-ok: retail's bytes at 0X2B5EA8
void *D_002B5EA8[10] = {(void *)1, (void *)0x2092, (void *)136, 0, (void *)136, 0, (void *)136, 0, (void *)0xffff0000, (void *)GetCurrentOscillatorWobble};

// data-ok: retail's bytes at 0X2B5ED0
void *D_002B5ED0[10] = {(void *)18, (void *)0x400, (void *)RefCallAddWrSwivelNoise, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5EF8
unsigned int D_002B5EF8[10] = {5, 2, 84, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5F20
unsigned int D_002B5F20[10] = {5, 18, 0x6e0, 0, 0x6e0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5F48
void *D_002B5F48[10] = {(void *)18, (void *)0x400, (void *)RefCallSetSlotSoSlot, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5F70
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5F70 = {
    "\012 ",
    {146, 0x16c, 0, 0x16c, 0, 0x16c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5F98
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B5F98 = {
    "\012 ",
    {146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B5FC0
unsigned int D_002B5FC0[10] = {0x201e, 146, 0x1c8, 0, 0x1c8, 0, 0x1c8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B5FE8
unsigned int D_002B5FE8[10] = {1, 146, 0x150, 0, 0x150, 0, 0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6010
unsigned int D_002B6010[10] = {1, 146, 0x154, 0, 0x154, 0, 0x154, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6038
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6038 = {
    "\012",
    {146, 0x158, 0, 0x158, 0, 0x158, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6060
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6060 = {
    "\012",
    {146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6088
unsigned int D_002B6088[10] = {1, 146, 0x168, 0, 0x168, 0, 0x168, 0, 0, 0};

// data-ok: retail's bytes at 0X2B60B0
void *D_002B60B0[10] = {(void *)1, (void *)0x122, (void *)0x21c, 0, (void *)0xffff0000, (void *)SetSlotSoSmp, (void *)0xffff0000, (void *)SetSlotSoSmp, 0, 0};

// data-ok: retail's bytes at 0X2B60D8
void *D_002B60D8[10] = {(void *)0x1036, (void *)34, (void *)0x220, 0, (void *)0xffff0000, (void *)SetSlotSoState, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6100
unsigned int D_002B6100[10] = {5, 146, 0x230, 0, 0x230, 0, 0x230, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6128
unsigned int D_002B6128[10] = {2, 146, 0x240, 0, 0x240, 0, 0x240, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6150
unsigned int D_002B6150[10] = {0, 146, 0x150, 0, 0x150, 0, 0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6178
void *D_002B6178[10] = {(void *)18, (void *)0x4401, (void *)RefCallStartFade, 0, (void *)RefCallStartFade, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B61A0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B61A0 = {
    "\015",
    {146, 80, 0, 80, 0, 80, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B61C8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B61C8 = {
    "\015",
    {146, 84, 0, 84, 0, 84, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B61F0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B61F0 = {
    "\015",
    {146, 88, 0, 88, 0, 88, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6218
unsigned int D_002B6218[10] = {1, 146, 92, 0, 92, 0, 92, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6240
unsigned int D_002B6240[10] = {1, 146, 100, 0, 100, 0, 100, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6268
unsigned int D_002B6268[10] = {1, 146, 96, 0, 96, 0, 96, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6290
unsigned int D_002B6290[10] = {0x103b, 146, 108, 0, 108, 0, 108, 0, 0, 0};

// data-ok: retail's bytes at 0X2B62B8
unsigned int D_002B62B8[10] = {1, 2, 16, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B62E0
unsigned int D_002B62E0[10] = {1, 2, 20, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6308
unsigned int D_002B6308[10] = {1, 2, 24, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6330
unsigned int D_002B6330[10] = {1, 2, 28, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6358
unsigned int D_002B6358[10] = {1, 2, 32, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6380
unsigned int D_002B6380[10] = {1, 2, 36, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B63A8
unsigned int D_002B63A8[10] = {1, 2, 40, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B63D0
unsigned int D_002B63D0[10] = {1, 2, 44, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B63F8
void *D_002B63F8[10] = {0, (void *)1, 0, 0, (void *)RefCallFVjoyButtonPressed, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6420
void *D_002B6420[10] = {0, (void *)1, 0, 0, (void *)RefCallFVjoyButtonHeld, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6448
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6448 = {
    "0 ",
    {146, 0x180, 0, 0x180, 0, 0x180, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6470
unsigned int D_002B6470[10] = {0, 146, 0x188, 0, 0x188, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6498
unsigned int D_002B6498[10] = {0, 146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B64C0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B64C0 = {
    "\012",
    {146, 0x19c, 0, 0x19c, 0, 0x19c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B64E8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B64E8 = {
    "\012",
    {146, 0x1a4, 0, 0x1a4, 0, 0x1a4, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6510
unsigned int D_002B6510[10] = {0x2006, 146, 0x1c0, 0, 0x1c0, 0, 0x1c0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6538
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6538 = {
    "p ",
    {146, 0x1c4, 0, 0x1c4, 0, 0x1c4, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6560
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6560 = {
    "0 ",
    {2, 0x1c8, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6588
unsigned int D_002B6588[10] = {1, 146, 0x18c, 0, 0x18c, 0, 0x18c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B65B0
unsigned int D_002B65B0[10] = {1, 146, 0x190, 0, 0x190, 0, 0x190, 0, 0, 0};

// data-ok: retail's bytes at 0X2B65D8
void *D_002B65D8[10] = {0, (void *)162, (void *)0x1cc, 0, (void *)0xffff0000, (void *)func_00226370, (void *)0x1cc, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6600
unsigned int D_002B6600[10] = {0x2002, 146, 0x1d0, 0, 0x1d0, 0, 0x1d0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6628
unsigned int D_002B6628[10] = {0, 146, 0x1d4, 0, 0x1d4, 0, 0x1d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6650
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6650 = {
    "\012",
    {146, 0x1ac, 0, 0x1ac, 0, 0x1ac, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6678
unsigned int D_002B6678[10] = {0x1030, 130, 0x124, 0, 0, 0, 0x124, 0, 0, 0};

// data-ok: retail's bytes at 0X2B66A0
unsigned int D_002B66A0[10] = {1, 146, 0x128, 0, 0x128, 0, 0x128, 0, 0, 0};

// data-ok: retail's bytes at 0X2B66C8
unsigned int D_002B66C8[10] = {14, 146, 0x12c, 0, 0x12c, 0, 0x12c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B66F0
unsigned int D_002B66F0[10] = {14, 146, 0x130, 0, 0x130, 0, 0x130, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6718
unsigned int D_002B6718[10] = {1, 146, 0x134, 0, 0x134, 0, 0x134, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6740
unsigned int D_002B6740[10] = {0x2002, 146, 0x138, 0, 0x138, 0, 0x138, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6768
void *D_002B6768[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B6790
void *D_002B6790[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B67B8
void *D_002B67B8[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B67E0
void *D_002B67E0[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B6808
void *D_002B6808[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B6830
void *D_002B6830[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B6858
void *D_002B6858[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B6880
void *D_002B6880[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberHnd};

// data-ok: retail's bytes at 0X2B68A8
void *D_002B68A8[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgSwitchClass, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B68D0
unsigned int D_002B68D0[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B68F8
unsigned int D_002B68F8[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6920
unsigned int D_002B6920[10] = {0x2002, 2, 0x16c, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6948
unsigned int D_002B6948[10] = {0x1011, 2, 0x170, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6970
void *D_002B6970[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgSwitchStage, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6998
void *D_002B6998[10] = {(void *)18, (void *)0x400, (void *)RefCallInitStgSwitchPreStage, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B69C0
void *D_002B69C0[10] = {(void *)18, (void *)0x400, (void *)RefCallSetStgSwitchStageHits, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B69E8
void *D_002B69E8[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddStgActionSelectObject, 0, 0};

// data-ok: retail's bytes at 0X2B6A10
void *D_002B6A10[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddStgActionExplodeObject, 0, 0};

// data-ok: retail's bytes at 0X2B6A38
void *D_002B6A38[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgActionShake, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6A60
void *D_002B6A60[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgActionRumble, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6A88
void *D_002B6A88[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgActionSound, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6AB0
void *D_002B6AB0[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddStgActionSpliceEvent, 0, 0};

// data-ok: retail's bytes at 0X2B6AD8
void *D_002B6AD8[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddStgActionShow, 0, 0};

// data-ok: retail's bytes at 0X2B6B00
void *D_002B6B00[10] = {(void *)18, (void *)0x401, (void *)RefCallAddStgActionShowGlob, 0, (void *)func_0010CC70, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6B28
void *D_002B6B28[10] = {(void *)18, (void *)0x401, (void *)RefCallAddStgActionEnablePart, 0, (void *)func_0010CD80, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6B50
void *D_002B6B50[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgActionHide, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6B78
void *D_002B6B78[10] = {(void *)18, (void *)0x401, (void *)RefCallAddStgActionHideGlob, 0, (void *)func_0010CF18, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6BA0
void *D_002B6BA0[10] = {(void *)18, (void *)0x401, (void *)RefCallAddStgActionDisablePart, 0, (void *)func_0010D028, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6BC8
void *D_002B6BC8[10] = {(void *)18, (void *)0x400, (void *)RefCallAddStgActionPostJob, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6BF0
unsigned int D_002B6BF0[10] = {0x104a, 18, 0x168, 0, 0x168, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6C18
void *D_002B6C18[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallSetStgSwitchHitter, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6C40
void *D_002B6C40[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStepStgSwitch, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6C68
void *D_002B6C68[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartMurrayLift, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6C90
void *D_002B6C90[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartMurrayThrow, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6CB8
void *D_002B6CB8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetMurrayStateF, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6CE0
void *D_002B6CE0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallResetMurrayGoalStack, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6D08
void *D_002B6D08[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartMurrayFlop, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6D30
unsigned int D_002B6D30[10] = {1, 130, 0x130, 0, 0, 0, 0x130, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6D58
unsigned int D_002B6D58[10] = {0x2002, 146, 224, 0, 224, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6D80
unsigned int D_002B6D80[10] = {2, 146, 240, 0, 240, 0, 240, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6DA8
unsigned int D_002B6DA8[10] = {2, 146, 0x100, 0, 0x100, 0, 0x100, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6DD0
unsigned int D_002B6DD0[10] = {2, 146, 0x110, 0, 0x110, 0, 0x110, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6DF8
unsigned int D_002B6DF8[10] = {0, 146, 0x120, 0, 0x120, 0, 0x120, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6E20
unsigned int D_002B6E20[10] = {1, 130, 0x11c, 0, 0, 0, 0x11c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6E48
unsigned int D_002B6E48[10] = {1, 130, 0x120, 0, 0, 0, 0x120, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6E70
unsigned int D_002B6E70[10] = {1, 130, 0x124, 0, 0, 0, 0x124, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6E98
unsigned int D_002B6E98[10] = {0x2002, 146, 0x118, 0, 0x118, 0, 0x118, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6EC0
struct {
    char m0[4];
    void *m1[9];
} D_002B6EC0 = {
    "0 ",
    {(void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_001BEAA8, 0, 0}
};

// data-ok: retail's bytes at 0X2B6EE8
void *D_002B6EE8[10] = {(void *)0x2004, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)RtAlo_AddLight, 0, 0};

// data-ok: retail's bytes at 0X2B6F10
void *D_002B6F10[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallRtAloShow, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6F38
void *D_002B6F38[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallRtAloHide, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6F60
unsigned int D_002B6F60[10] = {0x2002, 146, 0x10c, 0, 0x10c, 0, 0x10c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6F88
unsigned int D_002B6F88[10] = {1, 146, 0x110, 0, 0x110, 0, 0x110, 0, 0, 0};

// data-ok: retail's bytes at 0X2B6FB0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B6FB0 = {
    "r ",
    {146, 0x114, 0, 0x114, 0, 0x114, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B6FD8
void *D_002B6FD8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallVirtual198, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7000
void *D_002B7000[10] = {0, (void *)1, 0, 0, (void *)RefCallFStateAccepted, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7028
void *D_002B7028[10] = {(void *)0x2002, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)func_00184028, (void *)0xffff0000, (void *)func_00184028, 0, 0};

// data-ok: retail's bytes at 0X2B7050
void *D_002B7050[10] = {(void *)7, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)func_00184040, (void *)0xffff0000, (void *)func_00184040, 0, 0};

// data-ok: retail's bytes at 0X2B7078
void *D_002B7078[10] = {(void *)18, (void *)0x401, (void *)RefCallAttachPtAddRsmg, 0, (void *)RefCallAttachPtAddRsmg, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B70A0
void *D_002B70A0[10] = {(void *)18, (void *)0x401, (void *)RefCallAttachPtAddTaskStateRequest, 0, (void *)RefCallAttachPtAddTaskStateRequest, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B70C8
void *D_002B70C8[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B70F0
void *D_002B70F0[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B7118
void *D_002B7118[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B7140
void *D_002B7140[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B7168
void *D_002B7168[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B7190
void *D_002B7190[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B71B8
void *D_002B71B8[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B71E0
void *D_002B71E0[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberAttachPt};

// data-ok: retail's bytes at 0X2B7208
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7208 = {
    "0 ",
    {146, 0x180, 0, 0x180, 0, 0x180, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7230
unsigned int D_002B7230[10] = {6, 128, 0, 0, 0, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7258
unsigned int D_002B7258[10] = {6, 128, 0, 0, 0, 0, 0x18c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7280
unsigned int D_002B7280[10] = {6, 128, 0, 0, 0, 0, 0x194, 0, 0, 0};

// data-ok: retail's bytes at 0X2B72A8
unsigned int D_002B72A8[10] = {6, 146, 0x19c, 0, 0x19c, 0, 0x19c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B72D0
unsigned int D_002B72D0[10] = {0x1046, 146, 80, 0, 80, 0, 80, 0, 0, 0};

// data-ok: retail's bytes at 0X2B72F8
unsigned int D_002B72F8[10] = {1, 146, 84, 0, 84, 0, 84, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7320
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7320 = {
    "\012",
    {146, 88, 0, 88, 0, 88, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7348
unsigned int D_002B7348[10] = {1, 146, 96, 0, 96, 0, 96, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7370
unsigned int D_002B7370[10] = {0x1047, 146, 100, 0, 100, 0, 100, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7398
void *D_002B7398[10] = {(void *)0x2093, (void *)1, 0, 0, (void *)RefCallPhitfxSpawn, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B73C0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B73C0 = {
    "u ",
    {2, 20, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B73E8
unsigned int D_002B73E8[10] = {2, 18, 32, 0, 32, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7410
unsigned int D_002B7410[10] = {2, 18, 48, 0, 48, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7438
unsigned int D_002B7438[10] = {0x1047, 18, 84, 0, 84, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7460
void *D_002B7460[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallHitFxRemove, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7488
void *D_002B7488[10] = {0, (void *)4, (void *)0xffff0000, (void *)FHitFxGone, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B74B0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B74B0 = {
    "o ",
    {146, 0x164, 0, 0x164, 0, 0x164, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B74D8
unsigned int D_002B74D8[10] = {0x2088, 2, 0x168, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7500
unsigned int D_002B7500[10] = {0x1049, 146, 0x15c, 0, 0x15c, 0, 0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7528
void *D_002B7528[10] = {0, (void *)4, (void *)0xffff0000, (void *)FGadgetObjKept, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7550
void *D_002B7550[10] = {0, (void *)4, (void *)0xffff0000, (void *)FGadgetObjCanStick, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7578
unsigned int D_002B7578[10] = {0x1011, 146, 0x174, 0, 0x174, 0, 0x174, 0, 0, 0};

// data-ok: retail's bytes at 0X2B75A0
unsigned int D_002B75A0[10] = {5, 146, 0x178, 0, 0x178, 0, 0x178, 0, 0, 0};

// data-ok: retail's bytes at 0X2B75C8
void *D_002B75C8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStickGadgetObj, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B75F0
void *D_002B75F0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallDetonateGadgetObj, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7618
unsigned int D_002B7618[10] = {0x2002, 146, 0x16c, 0, 0x16c, 0, 0x16c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7640
unsigned int D_002B7640[10] = {1, 146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7668
unsigned int D_002B7668[10] = {0x2002, 146, 0x1b0, 0, 0x1b0, 0, 0x1b0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7690
unsigned int D_002B7690[10] = {0x2016, 146, 0x1010, 0, 0x1010, 0, 0x1010, 0, 0, 0};

// data-ok: retail's bytes at 0X2B76B8
unsigned int D_002B76B8[10] = {0x2016, 146, 0x1014, 0, 0x1014, 0, 0x1014, 0, 0, 0};

// data-ok: retail's bytes at 0X2B76E0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B76E0 = {
    "0 ",
    {146, 0x1050, 0, 0x1050, 0, 0x1050, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7708
void *D_002B7708[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetGuardScriptCommand, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7730
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7730 = {
    "m ",
    {146, 0x1064, 0, 0x1064, 0, 0x1064, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7758
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7758 = {
    "\011",
    {146, 0x1070, 0, 0x1070, 0, 0x1070, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7780
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7780 = {
    "\012",
    {146, 0x1080, 0, 0x1080, 0, 0x1080, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B77A8
unsigned int D_002B77A8[10] = {1, 146, 0x1088, 0, 0x1088, 0, 0x1088, 0, 0, 0};

// data-ok: retail's bytes at 0X2B77D0
unsigned int D_002B77D0[10] = {0, 144, 0, 0, 109, 0, 109, 0, 0, 0};

// data-ok: retail's bytes at 0X2B77F8
unsigned int D_002B77F8[10] = {0x1068, 130, 164, 0, 0, 0, 164, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7820
unsigned int D_002B7820[10] = {0, 130, 172, 0, 0, 0, 172, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7848
unsigned int D_002B7848[10] = {1, 146, 140, 0, 140, 0, 140, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7870
void *D_002B7870[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)func_0010DAF0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7898
void *D_002B7898[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)func_0010DB78, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B78C0
void *D_002B78C0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartBlotLabel, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B78E8
void *D_002B78E8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallRewindBlotLabel, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7910
void *D_002B7910[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSeekBlotLabel, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7938
void *D_002B7938[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSeekBlotLabelTime, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7960
void *D_002B7960[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSetBlotLabelListFromRef, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7988
unsigned int D_002B7988[10] = {16, 146, 204, 0, 204, 0, 204, 0, 0, 0};

// data-ok: retail's bytes at 0X2B79B0
unsigned int D_002B79B0[10] = {16, 146, 208, 0, 208, 0, 208, 0, 0, 0};

// data-ok: retail's bytes at 0X2B79D8
unsigned int D_002B79D8[10] = {16, 146, 212, 0, 212, 0, 212, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7A00
unsigned int D_002B7A00[10] = {16, 146, 216, 0, 216, 0, 216, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7A28
unsigned int D_002B7A28[10] = {16, 146, 220, 0, 220, 0, 220, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7A50
unsigned int D_002B7A50[10] = {16, 146, 224, 0, 224, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7A78
unsigned int D_002B7A78[10] = {16, 146, 228, 0, 228, 0, 228, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7AA0
unsigned int D_002B7AA0[10] = {16, 146, 232, 0, 232, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7AC8
unsigned int D_002B7AC8[10] = {16, 146, 236, 0, 236, 0, 236, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7AF0
unsigned int D_002B7AF0[10] = {16, 146, 240, 0, 240, 0, 240, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7B18
unsigned int D_002B7B18[10] = {16, 146, 0x110, 0, 0x110, 0, 0x110, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7B40
unsigned int D_002B7B40[10] = {16, 146, 0x114, 0, 0x114, 0, 0x114, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7B68
unsigned int D_002B7B68[10] = {16, 146, 0x118, 0, 0x118, 0, 0x118, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7B90
unsigned int D_002B7B90[10] = {16, 146, 0x11c, 0, 0x11c, 0, 0x11c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7BB8
unsigned int D_002B7BB8[10] = {16, 146, 0x120, 0, 0x120, 0, 0x120, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7BE0
unsigned int D_002B7BE0[10] = {0, 2, 0x110, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7C08
unsigned int D_002B7C08[10] = {0, 146, 0x114, 0, 0x114, 0, 0x114, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7C30
void *D_002B7C30[10] = {(void *)18, (void *)0x400, (void *)RefCallJobBlotAddOptionalJob, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7C58
void *D_002B7C58[10] = {(void *)18, (void *)0x400, (void *)RefCallJobBlotAddRequiredJob, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7C80
void *D_002B7C80[10] = {(void *)18, (void *)0x400, (void *)RefCallAddLootDef, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7CA8
void *D_002B7CA8[10] = {(void *)18, (void *)0x400, (void *)RefCallClearLootDef, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7CD0
void *D_002B7CD0[10] = {(void *)18, (void *)0x400, (void *)RefCallAddLootDefGlob, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7CF8
void *D_002B7CF8[10] = {(void *)6, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)func_0013C4D8};

// data-ok: retail's bytes at 0X2B7D20
unsigned int D_002B7D20[10] = {0x201e, 146, 0x164, 0, 0x164, 0, 0x164, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7D48
unsigned int D_002B7D48[10] = {2, 146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7D70
void *D_002B7D70[10] = {(void *)6, (void *)36, (void *)0xffff0000, (void *)LootId, (void *)0xffff0000, (void *)SelectLootDef, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7D98
void *D_002B7D98[10] = {(void *)6, (void *)0x2002, (void *)20, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_0013C4D8};

// data-ok: retail's bytes at 0X2B7DC0
void *D_002B7DC0[10] = {(void *)6, (void *)0x2002, (void *)4, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_0013C4D8};

// data-ok: retail's bytes at 0X2B7DE8
void *D_002B7DE8[10] = {0, (void *)0x2080, 0, 0, 0, 0, (void *)12, 0, (void *)0xffff0000, (void *)func_0013C4D8};

// data-ok: retail's bytes at 0X2B7E10
void *D_002B7E10[10] = {0, (void *)0x2080, 0, 0, 0, 0, (void *)8, 0, (void *)0xffff0000, (void *)func_0013C4D8};

// data-ok: retail's bytes at 0X2B7E38
void *D_002B7E38[10] = {0, (void *)0x2080, 0, 0, 0, 0, (void *)16, 0, (void *)0xffff0000, (void *)func_0013C4D8};

// data-ok: retail's bytes at 0X2B7E60
unsigned int D_002B7E60[10] = {0x1042, 2, 0x184, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7E88
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7E88 = {
    "% ",
    {2, 0x15c, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7EB0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7EB0 = {
    "4 ",
    {2, 0x160, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7ED8
unsigned int D_002B7ED8[10] = {6, 130, 0x184, 0, 0, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7F00
void *D_002B7F00[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallCrfodbSetLootId, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7F28
unsigned int D_002B7F28[10] = {0, 146, 0x190, 0, 0x190, 0, 0x190, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7F50
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B7F50 = {
    "g ",
    {2, 0x194, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B7F78
unsigned int D_002B7F78[10] = {6, 146, 0x188, 0, 0x188, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7FA0
unsigned int D_002B7FA0[10] = {6, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7FC8
unsigned int D_002B7FC8[10] = {1, 146, 0x18c, 0, 0x18c, 0, 0x18c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B7FF0
void *D_002B7FF0[10] = {0, (void *)1, 0, 0, (void *)RefCallFCanLease, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8018
void *D_002B8018[10] = {(void *)0x2002, (void *)1, 0, 0, (void *)RefCallPloLeaseCloneObject, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8040
void *D_002B8040[10] = {(void *)0x2002, (void *)4, (void *)0xffff0000, (void *)PloLeased, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8068
void *D_002B8068[10] = {(void *)0x2002, (void *)1, 0, 0, (void *)RefCallEnsureLeasedObject, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8090
unsigned int D_002B8090[10] = {0, 146, 228, 0, 228, 0, 228, 0, 0, 0};

// data-ok: retail's bytes at 0X2B80B8
void *D_002B80B8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallLockLeaseOfPlo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B80E0
void *D_002B80E0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallUnlockLeaseOfPlo, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8108
void *D_002B8108[10] = {(void *)0xa002, (void *)4, (void *)0xffff0000, (void *)RefClonePoolLeasedObjects, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8130
unsigned int D_002B8130[10] = {0x2003, 146, 0x15c, 0, 0x15c, 0, 0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8158
void *D_002B8158[10] = {(void *)0x200f, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B8180
void *D_002B8180[10] = {0, (void *)0x2092, (void *)4, 0, (void *)4, 0, (void *)4, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B81A8
void *D_002B81A8[10] = {(void *)1, (void *)0x2092, (void *)8, 0, (void *)8, 0, (void *)8, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B81D0
void *D_002B81D0[10] = {0, (void *)0x2092, (void *)12, 0, (void *)12, 0, (void *)12, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B81F8
void *D_002B81F8[10] = {(void *)0x106a, (void *)0x2092, (void *)16, 0, (void *)16, 0, (void *)16, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B8220
void *D_002B8220[10] = {(void *)16, (void *)0x2092, (void *)20, 0, (void *)20, 0, (void *)20, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B8248
void *D_002B8248[10] = {(void *)0x2002, (void *)0x2080, 0, 0, 0, 0, (void *)24, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B8270
void *D_002B8270[10] = {(void *)0x106c, (void *)0x2092, (void *)28, 0, (void *)28, 0, (void *)28, 0, (void *)0xffff0000, (void *)PmemberAttachZone};

// data-ok: retail's bytes at 0X2B8298
unsigned int D_002B8298[10] = {1, 130, 80, 0, 0, 0, 80, 0, 0, 0};

// data-ok: retail's bytes at 0X2B82C0
unsigned int D_002B82C0[10] = {1, 130, 84, 0, 0, 0, 84, 0, 0, 0};

// data-ok: retail's bytes at 0X2B82E8
unsigned int D_002B82E8[10] = {1, 130, 88, 0, 0, 0, 88, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8310
unsigned int D_002B8310[10] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8338
unsigned int D_002B8338[10] = {1, 146, 224, 0, 224, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8360
unsigned int D_002B8360[10] = {1, 146, 228, 0, 228, 0, 228, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8388
unsigned int D_002B8388[10] = {1, 146, 232, 0, 232, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2B83B0
unsigned int D_002B83B0[10] = {16, 146, 244, 0, 244, 0, 244, 0, 0, 0};

// data-ok: retail's bytes at 0X2B83D8
unsigned int D_002B83D8[10] = {16, 146, 248, 0, 248, 0, 248, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8400
unsigned int D_002B8400[10] = {16, 146, 252, 0, 252, 0, 252, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8428
unsigned int D_002B8428[10] = {0x2085, 146, 236, 0, 236, 0, 236, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8450
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B8450 = {
    "k ",
    {146, 0x100, 0, 0x100, 0, 0x100, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B8478
unsigned int D_002B8478[10] = {1, 146, 0x104, 0, 0x104, 0, 0x104, 0, 0, 0};

// data-ok: retail's bytes at 0X2B84A0
void *D_002B84A0[10] = {0, (void *)4, (void *)0xffff0000, (void *)FReconTargetDone, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B84C8
unsigned int D_002B84C8[10] = {0, 146, 0x10c, 0, 0x10c, 0, 0x10c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B84F0
unsigned int D_002B84F0[10] = {16, 146, 0x110, 0, 0x110, 0, 0x110, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8518
void *D_002B8518[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallStartWipe, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8540
void *D_002B8540[10] = {(void *)0x2002, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)SetCrvRopeStart, (void *)0xffff0000, (void *)SetCrvRopeStart, 0, 0};

// data-ok: retail's bytes at 0X2B8568
void *D_002B8568[10] = {(void *)0x2002, (void *)0x120, 0, 0, (void *)0xffff0000, (void *)SetCrvRopeEnd, (void *)0xffff0000, (void *)SetCrvRopeEnd, 0, 0};

// data-ok: retail's bytes at 0X2B8590
void *D_002B8590[10] = {(void *)1, (void *)0x124, (void *)0xffff0000, (void *)SEndCrvAttachment, (void *)0xffff0000, (void *)SetCrvRopeLength, (void *)0xffff0000, (void *)SetCrvRopeLength, 0, 0};

// data-ok: retail's bytes at 0X2B85B8
void *D_002B85B8[10] = {(void *)2, (void *)0x2092, 0, 0, 0, 0, 0, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B85E0
void *D_002B85E0[10] = {(void *)0x104b, (void *)0x124, (void *)0xffff0000, (void *)GetCrvRopeMode, (void *)0xffff0000, (void *)SetCrvRopeMode, (void *)0xffff0000, (void *)SetCrvRopeMode, 0, 0};

// data-ok: retail's bytes at 0X2B8608
void *D_002B8608[10] = {(void *)1, (void *)0x2092, (void *)100, 0, (void *)100, 0, (void *)100, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8630
void *D_002B8630[10] = {(void *)1, (void *)0x2092, (void *)108, 0, (void *)108, 0, (void *)108, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8658
void *D_002B8658[10] = {(void *)1, (void *)0x2092, (void *)116, 0, (void *)116, 0, (void *)116, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8680
void *D_002B8680[10] = {(void *)1, (void *)0x2092, (void *)124, 0, (void *)124, 0, (void *)124, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B86A8
void *D_002B86A8[10] = {(void *)1, (void *)0x2092, (void *)96, 0, (void *)96, 0, (void *)96, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B86D0
void *D_002B86D0[10] = {(void *)1, (void *)0x2092, (void *)104, 0, (void *)104, 0, (void *)104, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B86F8
void *D_002B86F8[10] = {(void *)1, (void *)0x2092, (void *)112, 0, (void *)112, 0, (void *)112, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8720
void *D_002B8720[10] = {(void *)1, (void *)0x2092, (void *)120, 0, (void *)120, 0, (void *)120, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8748
void *D_002B8748[10] = {(void *)1, (void *)0x2092, (void *)128, 0, (void *)128, 0, (void *)128, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8770
void *D_002B8770[10] = {(void *)1, (void *)0x2092, (void *)136, 0, (void *)136, 0, (void *)136, 0, (void *)0xffff0000, (void *)PattachCrv};

// data-ok: retail's bytes at 0X2B8798
void *D_002B8798[10] = {(void *)2, (void *)1, 0, 0, (void *)RefCallPosClosestOnCrv, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B87C0
void *D_002B87C0[10] = {(void *)1, (void *)36, (void *)0xffff0000, (void *)GetXfRefLimitLo, (void *)0xffff0000, (void *)SetXfRefLimitLo, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B87E8
void *D_002B87E8[10] = {(void *)1, (void *)36, (void *)0xffff0000, (void *)GetXfRefLimitHi, (void *)0xffff0000, (void *)SetXfRefLimitHi, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8810
void *D_002B8810[10] = {(void *)1, (void *)36, (void *)0xffff0000, (void *)func_001F8870, (void *)0xffff0000, (void *)func_001F8898, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8838
void *D_002B8838[10] = {(void *)1, (void *)0x2012, (void *)168, 0, (void *)168, 0, 0, 0, (void *)0xffff0000, (void *)XfRef_Wake};

// data-ok: retail's bytes at 0X2B8860
void *D_002B8860[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallXfRefSetGoalPointWorld, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8888
void *D_002B8888[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallXfRefSetGoalEulerWorld, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B88B0
void *D_002B88B0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallXfRefSetGoalRange, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B88D8
void *D_002B88D8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallXfRefSetKind16Params, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8900
void *D_002B8900[10] = {(void *)0x1011, (void *)36, (void *)0xffff0000, (void *)func_00256350, (void *)0xffff0000, (void *)func_00256328, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8928
void *D_002B8928[10] = {(void *)5, (void *)36, (void *)0xffff0000, (void *)func_00256318, (void *)0xffff0000, (void *)func_002562F0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8950
void *D_002B8950[10] = {(void *)1, (void *)36, (void *)0xffff0000, (void *)func_002562E0, (void *)0xffff0000, (void *)func_002562B8, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8978
void *D_002B8978[10] = {0, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_001628B0, 0, 0};

// data-ok: retail's bytes at 0X2B89A0
void *D_002B89A0[10] = {(void *)18, (void *)0x400, (void *)RefCallAddJobFailEvent, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B89C8
void *D_002B89C8[10] = {(void *)18, (void *)0x400, (void *)RefCallAddJobCompleteEvent, 0, 0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B89F0
void *D_002B89F0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallFailJob, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8A18
void *D_002B8A18[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallRestartJob, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8A40
void *D_002B8A40[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallCompleteJob, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8A68
unsigned int D_002B8A68[10] = {0, 146, 116, 0, 116, 0, 116, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8A90
unsigned int D_002B8A90[10] = {0, 146, 120, 0, 120, 0, 120, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8AB8
unsigned int D_002B8AB8[10] = {0x2085, 146, 100, 0, 100, 0, 100, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8AE0
unsigned int D_002B8AE0[10] = {0x2085, 146, 104, 0, 104, 0, 104, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8B08
unsigned int D_002B8B08[10] = {16, 146, 108, 0, 108, 0, 108, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8B30
unsigned int D_002B8B30[10] = {16, 146, 112, 0, 112, 0, 112, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8B58
unsigned int D_002B8B58[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8B80
unsigned int D_002B8B80[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8BA8
unsigned int D_002B8BA8[10] = {5, 2, 124, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8BD0
void *D_002B8BD0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallResetJob, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8BF8
void *D_002B8BF8[10] = {0, (void *)4, (void *)0xffff0000, (void *)FEndTaskComplete, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8C20
void *D_002B8C20[10] = {0, (void *)4, (void *)0xffff0000, (void *)FIsCurrentJob, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8C48
unsigned int D_002B8C48[10] = {0x1051, 2, 240, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8C70
unsigned int D_002B8C70[10] = {0x2002, 2, 244, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8C98
void *D_002B8C98[10] = {(void *)18, (void *)0x400, (void *)RefCallAddJobToggle, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8CC0
void *D_002B8CC0[10] = {(void *)18, (void *)0x400, (void *)RefCallAddJobAnim, 0, 0, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8CE8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B8CE8 = {
    "\012",
    {128, 0, 0, 0, 0, 156, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B8D10
void *D_002B8D10[10] = {(void *)18, (void *)0x400, (void *)RefCallSetJobCompleteAseg, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8D38
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B8D38 = {
    "\032 ",
    {0x8092, 204, 0, 204, 0, 204, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B8D60
unsigned int D_002B8D60[10] = {22, 128, 0, 0, 0, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8D88
unsigned int D_002B8D88[10] = {22, 128, 0, 0, 0, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8DB0
unsigned int D_002B8DB0[10] = {22, 128, 0, 0, 0, 0, 208, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8DD8
unsigned int D_002B8DD8[10] = {22, 128, 0, 0, 0, 0, 216, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8E00
unsigned int D_002B8E00[10] = {0x2084, 146, 124, 0, 124, 0, 124, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8E28
unsigned int D_002B8E28[10] = {16, 146, 92, 0, 92, 0, 92, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8E50
unsigned int D_002B8E50[10] = {0, 146, 96, 0, 96, 0, 96, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8E78
unsigned int D_002B8E78[10] = {5, 2, 100, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8EA0
void *D_002B8EA0[10] = {0, (void *)4, (void *)0xffff0000, (void *)FTaskComplete, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8EC8
void *D_002B8EC8[10] = {0, (void *)4, (void *)0xffff0000, (void *)FIsCurrentTask, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8EF0
void *D_002B8EF0[10] = {(void *)6, (void *)4, (void *)0xffff0000, (void *)func_00164098, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8F18
unsigned int D_002B8F18[10] = {0, 146, 108, 0, 108, 0, 108, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8F40
unsigned int D_002B8F40[10] = {0, 146, 112, 0, 112, 0, 112, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8F68
unsigned int D_002B8F68[10] = {0, 146, 116, 0, 116, 0, 116, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8F90
unsigned int D_002B8F90[10] = {6, 146, 184, 0, 184, 0, 184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8FB8
unsigned int D_002B8FB8[10] = {15, 146, 188, 0, 188, 0, 188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B8FE0
unsigned int D_002B8FE0[10] = {6, 146, 192, 0, 192, 0, 192, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9008
unsigned int D_002B9008[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9030
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9030 = {
    "\032 ",
    {0x8092, 196, 0, 196, 0, 196, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9058
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9058 = {
    "k ",
    {0x8092, 128, 0, 128, 0, 128, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9080
void *D_002B9080[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallRequestTaskState, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B90A8
void *D_002B90A8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallForceTaskState, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B90D0
unsigned int D_002B90D0[10] = {0x1051, 2, 244, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B90F8
unsigned int D_002B90F8[10] = {0x2002, 2, 248, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9120
void *D_002B9120[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSendTaskTimeLimit, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9148
unsigned int D_002B9148[10] = {1, 146, 120, 0, 120, 0, 120, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9170
unsigned int D_002B9170[10] = {0x104f, 2, 84, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9198
void *D_002B9198[10] = {(void *)18, (void *)0x400, (void *)RefCallAddTaskToggle, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B91C0
void *D_002B91C0[10] = {(void *)18, (void *)0x400, (void *)RefCallAddTaskAnim, 0, 0, 0, (void *)6, 0, 0, 0};

// data-ok: retail's bytes at 0X2B91E8
unsigned int D_002B91E8[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9210
void *D_002B9210[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallForceTaskLocked, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9238
void *D_002B9238[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefCallForceTaskActive, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9260
void *D_002B9260[10] = {(void *)18, (void *)0x4001, 0, 0, (void *)RefForceTaskComplete, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9288
void *D_002B9288[10] = {(void *)18, (void *)1, 0, 0, (void *)RefForceTaskClosed, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B92B0
void *D_002B92B0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSwitchCurrentTask, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B92D8
unsigned int D_002B92D8[10] = {22, 128, 0, 0, 0, 0, 200, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9300
unsigned int D_002B9300[10] = {22, 128, 0, 0, 0, 0, 208, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9328
unsigned int D_002B9328[10] = {22, 128, 0, 0, 0, 0, 216, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9350
unsigned int D_002B9350[10] = {22, 128, 0, 0, 0, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9378
unsigned int D_002B9378[10] = {22, 128, 0, 0, 0, 0, 232, 0, 0, 0};

// data-ok: retail's bytes at 0X2B93A0
void *D_002B93A0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefShowHudLabel, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B93C8
void *D_002B93C8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefClearHudLabel, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B93F0
unsigned int D_002B93F0[10] = {16, 2, 24, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9418
unsigned int D_002B9418[10] = {16, 2, 32, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9440
unsigned int D_002B9440[10] = {1, 130, 0x150, 0, 0, 0, 0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9468
unsigned int D_002B9468[10] = {5, 130, 0x158, 0, 0, 0, 0x158, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9490
unsigned int D_002B9490[10] = {0, 130, 0x154, 0, 0, 0, 0x154, 0, 0, 0};

// data-ok: retail's bytes at 0X2B94B8
unsigned int D_002B94B8[10] = {2, 146, 0x170, 0, 0x170, 0, 0x170, 0, 0, 0};

// data-ok: retail's bytes at 0X2B94E0
unsigned int D_002B94E0[10] = {1, 146, 0x168, 0, 0x168, 0, 0x168, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9508
unsigned int D_002B9508[10] = {0x2003, 146, 0x180, 0, 0x180, 0, 0x180, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9530
unsigned int D_002B9530[10] = {1, 146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9558
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9558 = {
    "\012 ",
    {130, 0x150, 0, 0, 0, 0x150, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9580
unsigned int D_002B9580[10] = {6, 130, 0x110, 0, 0, 0, 0x110, 0, 0, 0};

// data-ok: retail's bytes at 0X2B95A8
unsigned int D_002B95A8[10] = {7, 146, 0x154, 0, 0x154, 0, 0x154, 0, 0, 0};

// data-ok: retail's bytes at 0X2B95D0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B95D0 = {
    "\012",
    {146, 0x158, 0, 0x158, 0, 0x158, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B95F8
unsigned int D_002B95F8[10] = {0x2085, 146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9620
unsigned int D_002B9620[10] = {0x1055, 146, 0x150, 0, 0x150, 0, 0x150, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9648
unsigned int D_002B9648[10] = {0x2003, 130, 0x168, 0, 0, 0, 0x168, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9670
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9670 = {
    "0 ",
    {130, 0x16c, 0, 0, 0, 0x16c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9698
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9698 = {
    "0 ",
    {130, 0x170, 0, 0, 0, 0x170, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B96C0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B96C0 = {
    "0 ",
    {130, 0x174, 0, 0, 0, 0x174, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B96E8
unsigned int D_002B96E8[10] = {18, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9710
unsigned int D_002B9710[10] = {0x2084, 130, 0x188, 0, 0, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9738
unsigned int D_002B9738[10] = {0x1049, 130, 0x184, 0, 0, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9760
void *D_002B9760[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_001732E0, 0, 0};

// data-ok: retail's bytes at 0X2B9788
void *D_002B9788[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_00173318, 0, 0};

// data-ok: retail's bytes at 0X2B97B0
void *D_002B97B0[10] = {(void *)6, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_00173358, 0, 0};

// data-ok: retail's bytes at 0X2B97D8
unsigned int D_002B97D8[10] = {5, 146, 92, 0, 92, 0, 92, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9800
void *D_002B9800[10] = {(void *)0x2006, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)func_00173398, 0, 0};

// data-ok: retail's bytes at 0X2B9828
unsigned int D_002B9828[10] = {0, 146, 132, 0, 132, 0, 132, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9850
unsigned int D_002B9850[10] = {0, 146, 136, 0, 136, 0, 136, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9878
unsigned int D_002B9878[10] = {0, 146, 140, 0, 140, 0, 140, 0, 0, 0};

// data-ok: retail's bytes at 0X2B98A0
unsigned int D_002B98A0[10] = {1, 146, 128, 0, 128, 0, 128, 0, 0, 0};

// data-ok: retail's bytes at 0X2B98C8
void *D_002B98C8[10] = {(void *)2, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddSpawnerOffset, 0, 0};

// data-ok: retail's bytes at 0X2B98F0
unsigned int D_002B98F0[10] = {1, 146, 160, 0, 160, 0, 160, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9918
unsigned int D_002B9918[10] = {1, 146, 164, 0, 164, 0, 164, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9940
unsigned int D_002B9940[10] = {0x1067, 146, 172, 0, 172, 0, 172, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9968
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9968 = {
    "o ",
    {146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9990
void *D_002B9990[10] = {(void *)18, (void *)0x400, (void *)RefAddHubEntry, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B99B8
void *D_002B99B8[10] = {(void *)18, (void *)0x401, (void *)RefSetHubAllowedStates, 0, (void *)RefSetHubAllowedStates, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B99E0
void *D_002B99E0[10] = {(void *)18, (void *)0x400, (void *)RefAddGuardPost, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9A08
void *D_002B9A08[10] = {(void *)2, (void *)1, 0, 0, (void *)RefPosAimAtPlayer, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9A30
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9A30 = {
    "m ",
    {146, 0x2c0, 0, 0x2c0, 0, 0x2c0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9A58
void *D_002B9A58[10] = {(void *)18, (void *)0x400, (void *)RefAddDancerMove, 0, 0, 0, (void *)5, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9A80
unsigned int D_002B9A80[10] = {1, 146, 88, 0, 88, 0, 88, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9AA8
unsigned int D_002B9AA8[10] = {1, 146, 92, 0, 92, 0, 92, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9AD0
void *D_002B9AD0[10] = {(void *)18, (void *)0x400, (void *)RefAddRhythmCrowd, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9AF8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9AF8 = {
    "\012",
    {130, 0x234, 0, 0, 0, 0x234, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9B20
unsigned int D_002B9B20[10] = {5, 146, 0x280, 0, 0x280, 0, 0x280, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9B48
unsigned int D_002B9B48[10] = {11, 146, 0x28c, 0, 0x28c, 0, 0x28c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9B70
unsigned int D_002B9B70[10] = {1, 146, 0x298, 0, 0x298, 0, 0x298, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9B98
unsigned int D_002B9B98[10] = {1, 146, 0x29c, 0, 0x29c, 0, 0x29c, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9BC0
unsigned int D_002B9BC0[10] = {1, 146, 0x2a0, 0, 0x2a0, 0, 0x2a0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9BE8
unsigned int D_002B9BE8[10] = {1, 146, 0x2a4, 0, 0x2a4, 0, 0x2a4, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9C10
void *D_002B9C10[10] = {(void *)0x1059, (void *)0x122, (void *)80, 0, (void *)0xffff0000, (void *)SetRhythmState, (void *)0xffff0000, (void *)SetRhythmState, 0, 0};

// data-ok: retail's bytes at 0X2B9C38
unsigned int D_002B9C38[10] = {1, 2, 0x284, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9C60
void *D_002B9C60[10] = {(void *)18, (void *)1, 0, 0, (void *)RefResetRhythmScore, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9C88
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9C88 = {
    "3 ",
    {2, 16, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9CB0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9CB0 = {
    "q ",
    {2, 48, 0, 0, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9CD8
void *D_002B9CD8[10] = {(void *)18, (void *)1, 0, 0, (void *)RefJumpGuardScript, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9D00
void *D_002B9D00[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSendGuardNoticeMessage, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9D28
unsigned int D_002B9D28[10] = {0x105a, 146, 80, 0, 80, 0, 80, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9D50
void *D_002B9D50[10] = {(void *)18, (void *)0x400, (void *)RefAddWaypointNode, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9D78
unsigned int D_002B9D78[10] = {5, 146, 0x180, 0, 0x180, 0, 0x180, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9DA0
unsigned int D_002B9DA0[10] = {5, 146, 0x184, 0, 0x184, 0, 0x184, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9DC8
unsigned int D_002B9DC8[10] = {5, 146, 0x188, 0, 0x188, 0, 0x188, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9DF0
unsigned int D_002B9DF0[10] = {0x201e, 146, 0x190, 0, 0x190, 0, 0x190, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9E18
void *D_002B9E18[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSlot290, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9E40
void *D_002B9E40[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSlot298, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9E68
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9E68 = {
    "\011",
    {146, 0x1a0, 0, 0x1a0, 0, 0x1a0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9E90
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9E90 = {
    "\012",
    {146, 0x1b0, 0, 0x1b0, 0, 0x1b0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9EB8
void *D_002B9EB8[10] = {(void *)18, (void *)0x400, (void *)RefUseStepguardDeathAnimation, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9EE0
void *D_002B9EE0[10] = {(void *)18, (void *)0x400, (void *)RefCall1800D8, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9F08
struct {
    char m0[4];
    unsigned int m1[9];
} D_002B9F08 = {
    "~ ",
    {146, 0x2a0, 0, 0x2a0, 0, 0x2a0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2B9F30
unsigned int D_002B9F30[10] = {14, 146, 0x2a8, 0, 0x2a8, 0, 0x2a8, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9F58
void *D_002B9F58[10] = {(void *)18, (void *)0x400, (void *)RefChaser_SetStateAnim, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9F80
void *D_002B9F80[10] = {(void *)1, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)Chaser_SetTurnSmp, 0, 0};

// data-ok: retail's bytes at 0X2B9FA8
void *D_002B9FA8[10] = {(void *)1, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)Chaser_SetSpeedGain, 0, 0};

// data-ok: retail's bytes at 0X2B9FD0
unsigned int D_002B9FD0[10] = {0x2011, 146, 0x1d0, 0, 0x1d0, 0, 0x1d0, 0, 0, 0};

// data-ok: retail's bytes at 0X2B9FF8
unsigned int D_002B9FF8[10] = {0x2002, 146, 0x1d4, 0, 0x1d4, 0, 0x1d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA020
void *D_002BA020[10] = {(void *)18, (void *)0x401, (void *)RefChaser_SetStateDistanceRanges, 0, (void *)RefChaser_SetStateDistanceRanges, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA048
void *D_002BA048[10] = {(void *)18, (void *)0x401, (void *)RefChaser_SetStateAngleRanges, 0, (void *)RefChaser_SetStateAngleRanges, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA070
unsigned int D_002BA070[10] = {1, 146, 0x338, 0, 0x338, 0, 0x338, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA098
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA098 = {
    "\011",
    {146, 0x340, 0, 0x340, 0, 0x340, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA0C0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA0C0 = {
    "\011",
    {146, 0x350, 0, 0x350, 0, 0x350, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA0E8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA0E8 = {
    "\011",
    {146, 0x360, 0, 0x360, 0, 0x360, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA110
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA110 = {
    "\012",
    {146, 0x370, 0, 0x370, 0, 0x370, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA138
void *D_002BA138[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCall180478, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA160
unsigned int D_002BA160[10] = {0, 146, 0x1cc, 0, 0x1cc, 0, 0x1cc, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA188
unsigned int D_002BA188[10] = {1, 146, 0x1c4, 0, 0x1c4, 0, 0x1c4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA1B0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA1B0 = {
    "0 ",
    {146, 0x1d0, 0, 0x1d0, 0, 0x1d0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA1D8
unsigned int D_002BA1D8[10] = {1, 146, 0x1d4, 0, 0x1d4, 0, 0x1d4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA200
void *D_002BA200[10] = {(void *)18, (void *)0x400, (void *)RefGrab_SetStateAnim, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA228
void *D_002BA228[10] = {(void *)18, (void *)0x400, (void *)RefGrab_FAddRsmg, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA250
unsigned int D_002BA250[10] = {0x2003, 146, 0x1cc, 0, 0x1cc, 0, 0x1cc, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA278
void *D_002BA278[10] = {(void *)18, (void *)1, 0, 0, (void *)RefGrab_ReleasePlayer, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA2A0
void *D_002BA2A0[10] = {(void *)18, (void *)1, 0, 0, (void *)RefGrab_Trigger, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA2C8
unsigned int D_002BA2C8[10] = {0x2002, 146, 0x1c0, 0, 0x1c0, 0, 0x1c0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA2F0
void *D_002BA2F0[10] = {(void *)18, (void *)0x400, (void *)RefSwarm_AddGroup, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA318
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA318 = {
    "0 ",
    {146, 0x1c4, 0, 0x1c4, 0, 0x1c4, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA340
unsigned int D_002BA340[10] = {0x103c, 18, 36, 0, 36, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA368
unsigned int D_002BA368[10] = {0x103c, 18, 40, 0, 40, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA390
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA390 = {
    "\012",
    {18, 64, 0, 64, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA3B8
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA3B8 = {
    "\011",
    {18, 80, 0, 80, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA3E0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA3E0 = {
    "\012",
    {18, 96, 0, 96, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA408
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA408 = {
    "\012",
    {18, 72, 0, 72, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA430
unsigned int D_002BA430[10] = {1, 18, 104, 0, 104, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA458
unsigned int D_002BA458[10] = {1, 2, 116, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA480
unsigned int D_002BA480[10] = {1, 2, 120, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA4A8
unsigned int D_002BA4A8[10] = {0x1064, 18, 128, 0, 128, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA4D0
unsigned int D_002BA4D0[10] = {1, 18, 124, 0, 124, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA4F8
unsigned int D_002BA4F8[10] = {0x2016, 18, 132, 0, 132, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA520
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA520 = {
    "\012",
    {18, 136, 0, 136, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA548
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA548 = {
    "\012",
    {18, 144, 0, 144, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA570
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA570 = {
    "\012",
    {18, 152, 0, 152, 0, 0, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA598
unsigned int D_002BA598[10] = {0, 2, 160, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA5C0
unsigned int D_002BA5C0[10] = {0x1065, 18, 108, 0, 108, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA5E8
unsigned int D_002BA5E8[10] = {5, 18, 112, 0, 112, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA610
void *D_002BA610[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSpendVehicleGunAmmo, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA638
void *D_002BA638[10] = {(void *)18, (void *)0x400, (void *)RefAddVehicleWheel, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA660
void *D_002BA660[10] = {(void *)18, (void *)0x400, (void *)RefAddVehicleGun, 0, 0, 0, (void *)4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA688
void *D_002BA688[10] = {(void *)18, (void *)0x400, (void *)RefAddVehicleAxle, 0, 0, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA6B0
void *D_002BA6B0[10] = {(void *)0x2099, (void *)1, 0, 0, (void *)RefPgunFindVehicleGun, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA6D8
unsigned int D_002BA6D8[10] = {0x2002, 146, 0x5a4, 0, 0x5a4, 0, 0x5a4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA700
unsigned int D_002BA700[10] = {0x2011, 146, 0x5a8, 0, 0x5a8, 0, 0x5a8, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA728
void *D_002BA728[10] = {(void *)0x1063, (void *)34, (void *)0x180, 0, (void *)0xffff0000, (void *)SetVehicleState, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA750
unsigned int D_002BA750[10] = {5, 130, 0x55c, 0, 0, 0, 0x55c, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA778
unsigned int D_002BA778[10] = {5, 2, 0x560, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA7A0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA7A0 = {
    "~ ",
    {146, 0x568, 0, 0x568, 0, 0x568, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA7C8
unsigned int D_002BA7C8[10] = {0, 146, 0x564, 0, 0x564, 0, 0x564, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA7F0
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA7F0 = {
    "o ",
    {146, 0x56c, 0, 0x56c, 0, 0x56c, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA818
void *D_002BA818[10] = {(void *)5, (void *)1, 0, 0, (void *)RefCAmmoVehicle, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA840
void *D_002BA840[10] = {(void *)18, (void *)1, 0, 0, (void *)RefSetVehicleAmmo, 0, (void *)2, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA868
void *D_002BA868[10] = {(void *)18, (void *)0x400, (void *)RefSetVehicleAmmoType, 0, 0, 0, (void *)3, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA890
unsigned int D_002BA890[10] = {14, 146, 0x59c, 0, 0x59c, 0, 0x59c, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA8B8
unsigned int D_002BA8B8[10] = {0x1065, 146, 0x158, 0, 0x158, 0, 0x158, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA8E0
unsigned int D_002BA8E0[10] = {5, 146, 0x15c, 0, 0x15c, 0, 0x15c, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA908
struct {
    char m0[4];
    unsigned int m1[9];
} D_002BA908 = {
    "o ",
    {146, 0x160, 0, 0x160, 0, 0x160, 0, 0, 0}
};

// data-ok: retail's bytes at 0X2BA930
void *D_002BA930[10] = {(void *)18, (void *)1, 0, 0, (void *)RefCallSlot2D0, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA958
unsigned int D_002BA958[10] = {5, 146, 0x1f0, 0, 0x1f0, 0, 0x1f0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA980
unsigned int D_002BA980[10] = {16, 146, 0x1f4, 0, 0x1f4, 0, 0x1f4, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA9A8
unsigned int D_002BA9A8[10] = {16, 146, 0x1f8, 0, 0x1f8, 0, 0x1f8, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA9D0
unsigned int D_002BA9D0[10] = {0x1049, 146, 0x200, 0, 0x200, 0, 0x200, 0, 0, 0};

// data-ok: retail's bytes at 0X2BA9F8
unsigned int D_002BA9F8[10] = {16, 146, 0x1fc, 0, 0x1fc, 0, 0x1fc, 0, 0, 0};

// data-ok: retail's bytes at 0X2BAA20
void *D_002BAA20[10] = {(void *)18, (void *)1, 0, 0, (void *)RefStartKeypad, 0, (void *)1, 0, 0, 0};

// data-ok: retail's bytes at 0X2BAA48
unsigned int D_002BAA48[10] = {0x106c, 146, 224, 0, 224, 0, 224, 0, 0, 0};

// data-ok: retail's bytes at 0X2BAA70
unsigned int D_002BAA70[10] = {0x106e, 146, 0x120, 0, 0x120, 0, 0x120, 0, 0, 0};

// data-ok: retail's bytes at 0X2BAA98
void *D_002BAA98[10] = {(void *)0x2002, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddPzlinkTarget, 0, 0};

// data-ok: retail's bytes at 0X2BAAC0
void *D_002BAAC0[10] = {(void *)2, (void *)0x100, 0, 0, 0, 0, (void *)0xffff0000, (void *)AddPzlinkTargetPos, 0, 0};
#else
// The host form (include/eopid.h): each record decoded from the words above, its marker naming retail's address. A PMF word pair
// {0xffff0000 + delta, fn} is {delta, -1, {fn}}; an offset or count in a slot's low word is ibGet, ibSet, ibLoad or cArg; a plain
// function in it is pfnLoad or pfnMethod. A virtual PMF ({index << 16, 12}: RefSetPeopid reads the vtable entry at index * 8 - 8, so
// index - 1 is the slot) names a thunk that makes the same virtual call, as D_002A5630 does (src/rodata/new_17dd70_2a5630.cpp), where
// the class declares the slot. D_002ACA88's 0x2B0000 is such an index (Splat read it as the label D_002B0000 and cut D_002AFFF8 in
// two: here it is one record).
#include "eopid.h"
#include "lo.h"
#include "po.h"
#include "jt.h"
#include "dprize.h"

// LO slot 29, TranslateToPos (QW): the setter of a position (getter PosLoWorld)
static void CallLoTranslateToPos(LO *plo, QW pos) { plo->TranslateToPos(pos); }
// LO slot 30 (a matrix): the setter of a matrix (getter PmatLoWorld)
static void CallLoSlot30(LO *plo, void *pv) { plo->Slot30(pv); }
// LO slot 33, GetVelocityVec: a vector getter
static QW CallLoGetVelocityVec(LO *plo) { return plo->GetVelocityVec(); }
// LO slot 34: a vector getter
static QW CallLoSlot34(LO *plo) { return plo->Slot34(); }
// LO slot 35 (QW): the setter paired with slot 33
static void CallLoSlot35(LO *plo, QW vec) { plo->Slot35(vec); }
// LO slot 36 (QW): the setter paired with slot 34
static void CallLoSlot36(LO *plo, QW vec) { plo->Slot36(vec); }
// LO slot 42 (float): the setter of the float at 0x38 (the getter reads it)
static void CallLoSlot42(LO *plo, float value) { plo->Slot42(value); }
// DPRIZE slot 76, SetDprizes: the setter of dprizes at 0x150 (the getter reads it)
static void CallDprizeSetDprizes(DPRIZE *pdprize, int dprizes) { pdprize->SetDprizes(dprizes); }
// PO slot 77, NAlertLevel: an int getter
static int CallPoNAlertLevel(PO *ppo) { return ppo->NAlertLevel(); }
// PO slot 79, SetPlayable: the setter of GetPoVjoyMode
static void CallPoSetPlayable(PO *ppo, int vjoym) { ppo->SetPlayable(vjoym); }
// JT slot 89: an int getter
static int CallJtSlot89(JT *pjt) { return pjt->Slot89(); }

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC880
EOPID D_002AC880 = {7, 4, {pmfGet: {0, -1, {CidGetBasic}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC8A8
EOPID D_002AC8A8 = {0x2000, 4, {pmfGet: {0, -1, {func_00132ED0}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC8D0
EOPID D_002AC8D0 = {0, 1, {}, {pfnMethod: RefCallFIsBasicDerivedFrom}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC8F8
EOPID D_002AC8F8 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionBool}, {pfnMethod: RefCallEnsureOptionBool}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC920
EOPID D_002AC920 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionInt}, {pfnMethod: RefCallEnsureOptionInt}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC948
EOPID D_002AC948 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionFloat}, {pfnMethod: RefCallEnsureOptionFloat}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC970
EOPID D_002AC970 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionClq}, {pfnMethod: RefCallEnsureOptionClq}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC998
EOPID D_002AC998 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionLm}, {pfnMethod: RefCallEnsureOptionLm}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC9C0
EOPID D_002AC9C0 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionInt_132d88}, {pfnMethod: RefCallEnsureOptionInt_132d88}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AC9E8
EOPID D_002AC9E8 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionVector}, {pfnMethod: RefCallEnsureOptionVector}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACA10
EOPID D_002ACA10 = {0x12, 0x401, {pfnLoad: RefCallEnsureOptionBasicNull}, {pfnMethod: RefCallEnsureOptionBasicNull}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACA38
EOPID D_002ACA38 = {0x12, 1, {}, {pfnMethod: RefCallSendLoSpliceEvent5}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACA60
EOPID D_002ACA60 = {0x12, 1, {}, {pfnMethod: RefCallSendLoSpliceEvent6}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACA88; slot 42 through CallLoSlot42, slot 42 through CallLoSlot42
EOPID D_002ACA88 = {1, 0x122, {ibGet: 0x38}, {pmfSet: {0, -1, {(void (*)())CallLoSlot42}}}, {pmfLoad: {0, -1, {(void (*)())CallLoSlot42}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACAB0
EOPID D_002ACAB0 = {0x1008, 0x124, {pmfGet: {0, -1, {func_001A6C90}}}, {pmfSet: {0, -1, {SetAloFreezeMode}}}, {pmfLoad: {0, -1, {SetAloFreezeMode}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACAD8
EOPID D_002ACAD8 = {6, 2, {ibGet: 0x18}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACB00
EOPID D_002ACB00 = {6, 4, {pmfGet: {0, -1, {func_001A6260}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACB28
EOPID D_002ACB28 = {0, 1, {}, {pfnMethod: RefCallFLoHasOid}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACB50
EOPID D_002ACB50 = {0x2006, 4, {pmfGet: {0, -1, {PpoolFromLoClone}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACB78
EOPID D_002ACB78 = {0x2030, 2, {ibGet: 0x10}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACBA0
EOPID D_002ACBA0 = {0x12, 1, {}, {pfnMethod: RefCallAttachLo}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACBC8; slot 29 through CallLoTranslateToPos
EOPID D_002ACBC8 = {2, 0x24, {pmfGet: {0, -1, {PosLoWorld}}}, {pmfSet: {0, -1, {(void (*)())CallLoTranslateToPos}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACBF0; slot 30 through CallLoSlot30
EOPID D_002ACBF0 = {4, 0x24, {pmfGet: {0, -1, {PmatLoWorld}}}, {pmfSet: {0, -1, {(void (*)())CallLoSlot30}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACC18
EOPID D_002ACC18 = {2, 0x24, {pmfGet: {0, -1, {GetLoEulerDegrees}}}, {pmfSet: {0, -1, {SetLoEulerDegrees}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACC40
EOPID D_002ACC40 = {0x12, 1, {}, {pfnMethod: RefCallSetLoPosMatFromLo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACC68
EOPID D_002ACC68 = {0x12, 0x4401, {pfnLoad: RefCallAddLo}, {pfnMethod: RefCallAddLo}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACC90
EOPID D_002ACC90 = {0x12, 0x4401, {pfnLoad: RefCallDeferLoRemove}, {pfnMethod: RefCallRemoveLo}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACCB8
EOPID D_002ACCB8 = {0, 4, {pmfGet: {0, -1, {func_00259AE8}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACCE0
EOPID D_002ACCE0 = {6, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACD08; slot 33 through CallLoGetVelocityVec, slot 35 through CallLoSlot35, slot 35 through CallLoSlot35
EOPID D_002ACD08 = {2, 0x124, {pmfGet: {0, -1, {(void (*)())CallLoGetVelocityVec}}}, {pmfSet: {0, -1, {(void (*)())CallLoSlot35}}}, {pmfLoad: {0, -1, {(void (*)())CallLoSlot35}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACD30; slot 34 through CallLoSlot34, slot 36 through CallLoSlot36, slot 36 through CallLoSlot36
EOPID D_002ACD30 = {2, 0x124, {pmfGet: {0, -1, {(void (*)())CallLoSlot34}}}, {pmfSet: {0, -1, {(void (*)())CallLoSlot36}}}, {pmfLoad: {0, -1, {(void (*)())CallLoSlot36}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACD58
EOPID D_002ACD58 = {5, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACD80
EOPID D_002ACD80 = {0, 0x104, {pmfGet: {0, -1, {func_001A6E70}}}, {}, {pmfLoad: {0, -1, {func_001A6E38}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACDA8
EOPID D_002ACDA8 = {0x1001, 0x120, {}, {pmfSet: {0, -1, {SetSoCnstrForce}}}, {pmfLoad: {0, -1, {SetSoCnstrForce}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACDD0
EOPID D_002ACDD0 = {0x1001, 0x120, {}, {pmfSet: {0, -1, {SetSoCnstrTorque}}}, {pmfLoad: {0, -1, {SetSoCnstrTorque}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACDF8
EOPID D_002ACDF8 = {2, 0x124, {pmfGet: {0, -1, {GetSoDvGravity}}}, {pmfSet: {0, -1, {SetSoDvGravity}}}, {pmfLoad: {0, -1, {SetSoDvGravity}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACE20
EOPID D_002ACE20 = {1, 0xa2, {ibGet: 0x13c}, {pmfSet: {0, -1, {SetSoSShadow}}}, {ibLoad: 0x13c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACE48
EOPID D_002ACE48 = {0, 0x124, {pmfGet: {0, -1, {func_001F6960}}}, {pmfSet: {0, -1, {SetSoIntersectionFlag}}}, {pmfLoad: {0, -1, {SetSoIntersectionFlag}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACE70
EOPID D_002ACE70 = {0, 0x24, {pmfGet: {0, -1, {GetSoNoXpsAll}}}, {pmfSet: {0, -1, {SetSoNoXpsAll}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACE98
EOPID D_002ACE98 = {0, 0x120, {}, {pmfSet: {0, -1, {func_001F7F48}}}, {pmfLoad: {0, -1, {func_001F7F48}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACEC0
EOPID D_002ACEC0 = {0, 0x100, {}, {}, {pmfLoad: {0, -1, {SetAloRenderedHierarchy}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACEE8
EOPID D_002ACEE8 = {6, 0x120, {}, {pmfSet: {0, -1, {SetAloSelectedOid}}}, {pmfLoad: {0, -1, {SetAloSelectedOid}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACF10
EOPID D_002ACF10 = {0x12, 0x401, {pfnLoad: RefCallClearAloSelectedOid}, {pfnMethod: RefCallClearAloSelectedOid}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACF38
EOPID D_002ACF38 = {0, 1, {}, {pfnMethod: func_00100C80}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACF60
EOPID D_002ACF60 = {0x12, 0x401, {pfnLoad: RefCallShowAloGlob}, {pfnMethod: RefCallShowAloGlob}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACF88
EOPID D_002ACF88 = {0x12, 0x401, {pfnLoad: RefCallHideAloGlob}, {pfnMethod: RefCallHideAloGlob}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACFB0
EOPID D_002ACFB0 = {0x12, 0x401, {pfnLoad: RefCallEnableAloPart}, {pfnMethod: RefCallEnableAloPart}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ACFD8
EOPID D_002ACFD8 = {0x12, 0x401, {pfnLoad: RefCallDisableAloPart}, {pfnMethod: RefCallDisableAloPart}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD000
EOPID D_002AD000 = {0x12, 0x401, {pfnLoad: RefCallSetAloPartGrftak}, {pfnMethod: RefCallSetAloPartGrftak}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD028
EOPID D_002AD028 = {0x1011, 0x2092, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {0, -1, {func_001F7B98}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD050
EOPID D_002AD050 = {1, 0x2092, {ibGet: 0xec}, {ibSet: 0xec}, {ibLoad: 0xec}, {0, -1, {func_001F7B98}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD078
EOPID D_002AD078 = {0, 0x2092, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {0, -1, {func_001F7B98}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD0A0
EOPID D_002AD0A0 = {0, 0x124, {pmfGet: {0, -1, {func_001F8500}}}, {pmfSet: {0, -1, {func_001F84D0}}}, {pmfLoad: {0, -1, {func_001F84D0}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD0C8
EOPID D_002AD0C8 = {0x12, 0x401, {pfnLoad: RefCallSetAloInteract}, {pfnMethod: RefCallSetAloInteract}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD0F0
EOPID D_002AD0F0 = {5, 1, {}, {pfnMethod: RefCallGrficFromAlo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD118
EOPID D_002AD118 = {0x12, 1, {}, {pfnMethod: RefCallFadeAloOut}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD140
EOPID D_002AD140 = {0x12, 1, {}, {pfnMethod: RefCallFadeAloIn}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD168
EOPID D_002AD168 = {1, 0x122, {ibGet: 0x12c}, {pmfSet: {0, -1, {SetAloAlpha}}}, {pmfLoad: {0, -1, {SetAloAlpha}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD190
EOPID D_002AD190 = {1, 0x122, {ibGet: 0x130}, {pmfSet: {0, -1, {SetAloFadeRate}}}, {pmfLoad: {0, -1, {SetAloFadeRate}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD1B8
EOPID D_002AD1B8 = {1, 0x2092, {ibGet: 0xd4}, {ibSet: 0xd4}, {ibLoad: 0xd4}, {0, -1, {func_001F7BF0}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD1E0
EOPID D_002AD1E0 = {1, 0x2092, {ibGet: 0xd8}, {ibSet: 0xd8}, {ibLoad: 0xd8}, {0, -1, {func_001F7BF0}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD208
EOPID D_002AD208 = {0x1032, 0x124, {pmfGet: {0, -1, {func_001F7EF0}}}, {pmfSet: {0, -1, {SetSoSphereKind}}}, {pmfLoad: {0, -1, {SetSoSphereKind}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD230
EOPID D_002AD230 = {0x103d, 0x104, {pmfGet: {0, -1, {func_001F2740}}}, {}, {pmfLoad: {0, -1, {func_001F2718}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD258
EOPID D_002AD258 = {0, 0x124, {pmfGet: {0, -1, {func_001F7F08}}}, {pmfSet: {0, -1, {SetSoNoSafePoint}}}, {pmfLoad: {0, -1, {SetSoNoSafePoint}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD280
EOPID D_002AD280 = {0x12, 1, {}, {pfnMethod: RefCallSetAloScrollingMasterSpeeds}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD2A8
EOPID D_002AD2A8 = {0x12, 1, {}, {pfnMethod: RefCallSetAloScrollingOffsets}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD2D0
EOPID D_002AD2D0 = {0x208a, 1, {}, {pfnMethod: RefCallPsaaFindAlo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD2F8
EOPID D_002AD2F8 = {1, 0x92, {ibGet: 0xa0}, {ibSet: 0xa0}, {ibLoad: 0xa0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD320
EOPID D_002AD320 = {2, 0x92, {ibGet: 0x90}, {ibSet: 0x90}, {ibLoad: 0x90}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD348
EOPID D_002AD348 = {0, 0x124, {pmfGet: {0, -1, {func_001F2758}}}, {pmfSet: {0, -1, {func_001F2768}}}, {pmfLoad: {0, -1, {func_001F2768}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD370
EOPID D_002AD370 = {0x1040, 0x124, {pmfGet: {0, -1, {GetSoImpactKind}}}, {pmfSet: {0, -1, {SetSoImpactKind}}}, {pmfLoad: {0, -1, {SetSoImpactKind}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD398
EOPID D_002AD398 = {5, 0x124, {pmfGet: {0, -1, {func_001F7B68}}}, {pmfSet: {0, -1, {func_001F7B58}}}, {pmfLoad: {0, -1, {func_001F7B58}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD3C0
EOPID D_002AD3C0 = {5, 0x124, {pmfGet: {0, -1, {func_001F7B88}}}, {pmfSet: {0, -1, {func_001F7B78}}}, {pmfLoad: {0, -1, {func_001F7B78}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD3E8
EOPID D_002AD3E8 = {0x2086, 1, {}, {pfnMethod: RefCallPasegaFindAlo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD410
EOPID D_002AD410 = {0x2088, 1, {}, {pfnMethod: RefCallPsmaFindAlo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD438
EOPID D_002AD438 = {2, 0x124, {pmfGet: {0, -1, {GetSoVelocityLocal}}}, {pmfSet: {0, -1, {SetSoVelocityLocal}}}, {pmfLoad: {0, -1, {SetSoVelocityLocal}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD460
EOPID D_002AD460 = {2, 0x124, {pmfGet: {0, -1, {GetSoAngularVelocityLocal}}}, {pmfSet: {0, -1, {SetSoAngularVelocityLocal}}}, {pmfLoad: {0, -1, {SetSoAngularVelocityLocal}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD488
EOPID D_002AD488 = {0x2095, 1, {}, {pfnMethod: RefCallPhandleNewAloEmitter}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD4B0
EOPID D_002AD4B0 = {0x2096, 1, {}, {pfnMethod: RefCallPhandleNewAloPart}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD4D8
EOPID D_002AD4D8 = {0x12, 0x401, {pfnLoad: func_00101608}, {pfnMethod: func_00101608}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD500
EOPID D_002AD500 = {1, 0x124, {pmfGet: {0, -1, {func_001F83E0}}}, {pmfSet: {0, -1, {func_001F83B0}}}, {pmfLoad: {0, -1, {func_001F83B0}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD528
EOPID D_002AD528 = {1, 0x124, {pmfGet: {0, -1, {func_001F8440}}}, {pmfSet: {0, -1, {func_001F8410}}}, {pmfLoad: {0, -1, {func_001F8410}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD550
EOPID D_002AD550 = {1, 0x124, {pmfGet: {0, -1, {func_001F84A0}}}, {pmfSet: {0, -1, {func_001F8470}}}, {pmfLoad: {0, -1, {func_001F8470}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD578
EOPID D_002AD578 = {0x2011, 4, {pmfGet: {0, -1, {GetSoPathzone}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD5A0; virtual slot 9 kept (classes 138 to 144: no header declares it), a host traps on it
EOPID D_002AD5A0 = {1, 4, {pmfGet: {0, 10, {delta2: 12}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD5C8
EOPID D_002AD5C8 = {0xa, 0x12, {ibGet: 0x50}, {ibSet: 0x50}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD5F0
EOPID D_002AD5F0 = {0xa, 0x12, {ibGet: 0x58}, {ibSet: 0x58}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD618
EOPID D_002AD618 = {0xa, 0x12, {ibGet: 0x50}, {ibSet: 0x50}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD640
EOPID D_002AD640 = {0xa, 0x12, {ibGet: 0x58}, {ibSet: 0x58}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD668
EOPID D_002AD668 = {0xa, 0x12, {ibGet: 0x50}, {ibSet: 0x50}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD690
EOPID D_002AD690 = {1, 0x12, {ibGet: 0x50}, {ibSet: 0x50}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD6B8
EOPID D_002AD6B8 = {0xa, 0x12, {ibGet: 0x54}, {ibSet: 0x54}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD6E0
EOPID D_002AD6E0 = {1, 0x12, {ibGet: 0x5c}, {ibSet: 0x5c}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD708
EOPID D_002AD708 = {1, 0x22, {ibGet: 0x78}, {pmfSet: {0, -1, {SetEyesClosed__FP4EYESf}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD730
EOPID D_002AD730 = {0x12, 1, {}, {pfnMethod: RefCallSetScrollerMasterSpeeds}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD758
EOPID D_002AD758 = {1, 0x12, {ibGet: 0x50}, {ibSet: 0x50}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD780
EOPID D_002AD780 = {1, 0x12, {ibGet: 0x54}, {ibSet: 0x54}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD7A8
EOPID D_002AD7A8 = {1, 0x12, {ibGet: 0x58}, {ibSet: 0x58}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD7D0
EOPID D_002AD7D0 = {1, 0x12, {ibGet: 0x5c}, {ibSet: 0x5c}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD7F8
EOPID D_002AD7F8 = {0x12, 0x400, {pfnLoad: RefCallAddProxySnd}, {}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD820
EOPID D_002AD820 = {0x12, 0x400, {pfnLoad: RefCallAddProxySlotSource}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD848
EOPID D_002AD848 = {0xe, 0x2080, {}, {}, {}, {0, -1, {Proxy_PsndDefault}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD870
EOPID D_002AD870 = {1, 0x2080, {}, {}, {ibLoad: 4}, {0, -1, {Proxy_PsndDefault}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD898
EOPID D_002AD898 = {1, 0x2080, {}, {}, {ibLoad: 8}, {0, -1, {Proxy_PsndDefault}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD8C0
EOPID D_002AD8C0 = {1, 0x2080, {}, {}, {ibLoad: 0xc}, {0, -1, {Proxy_PsndDefault}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD8E8
EOPID D_002AD8E8 = {1, 0x2080, {}, {}, {ibLoad: 0x10}, {0, -1, {Proxy_PsndDefault}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD910
EOPID D_002AD910 = {0x2086, 1, {}, {pfnMethod: RefCallPasegaApplyAseg}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD938
EOPID D_002AD938 = {0x12, 0x400, {pfnLoad: RefCallSetAsegDefault}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD960
EOPID D_002AD960 = {0x2086, 1, {}, {pfnMethod: RefCallPasegaEnsureAseg}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD988
EOPID D_002AD988 = {1, 0xa2, {ibGet: 0x78}, {pmfSet: {0, -1, {SetAsegsvtMaster}}}, {ibLoad: 0x78}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD9B0
EOPID D_002AD9B0 = {9, 0x82, {ibGet: 0x80}, {}, {ibLoad: 0x80}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AD9D8
EOPID D_002AD9D8 = {0xa, 0x82, {ibGet: 0x90}, {}, {ibLoad: 0x90}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADA00
EOPID D_002ADA00 = {5, 0x92, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADA28
EOPID D_002ADA28 = {0, 0x92, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADA50
EOPID D_002ADA50 = {1, 2, {ibGet: 0x74}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADA78
EOPID D_002ADA78 = {1, 1, {}, {pfnMethod: RefCallTFindAsegLabel}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADAA0
EOPID D_002ADAA0 = {0x206d, 2, {ibGet: 0x14}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADAC8
EOPID D_002ADAC8 = {0x2030, 2, {ibGet: 0x18}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADAF0
EOPID D_002ADAF0 = {1, 2, {ibGet: 0x1c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADB18
EOPID D_002ADB18 = {1, 0x22, {ibGet: 0x44}, {pmfSet: {0, -1, {SetAsegaSpeed}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADB40
EOPID D_002ADB40 = {1, 0x22, {ibGet: 0x48}, {pmfSet: {0, -1, {SetAsegaMasterSpeed}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADB68
EOPID D_002ADB68 = {0x12, 1, {}, {pfnMethod: RefCallSetAsegaPriority}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADB90
EOPID D_002ADB90 = {0, 0x22, {ibGet: 0x58}, {pmfSet: {0, -1, {SetAsegaHandsOff}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADBB8
EOPID D_002ADBB8 = {0x12, 1, {}, {pfnMethod: RefCallSeekAsega}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADBE0
EOPID D_002ADBE0 = {0x12, 1, {}, {pfnMethod: RefCallRetractAsega}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADC08
EOPID D_002ADC08 = {0x12, 1, {}, {pfnMethod: RefCallSnapAsega}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADC30
EOPID D_002ADC30 = {0, 4, {pmfGet: {0, -1, {FAsegaGone}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADC58
EOPID D_002ADC58 = {0x12, 1, {}, {pfnMethod: RefCallPauseAmb}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADC80
EOPID D_002ADC80 = {0x12, 1, {}, {pfnMethod: RefCallContinueAmb}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADCA8
EOPID D_002ADCA8 = {0x12, 1, {}, {pfnMethod: RefCallStopAmb}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADCD0
EOPID D_002ADCD0 = {1, 0x22, {ibGet: 0x10}, {pmfSet: {0, -1, {SetAmbVolume}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADCF8
EOPID D_002ADCF8 = {5, 0x22, {ibGet: 0x14}, {pmfSet: {0, -1, {SetAmbPan}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADD20
EOPID D_002ADD20 = {1, 0x22, {ibGet: 0x18}, {pmfSet: {0, -1, {SetAmbPitch}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADD48
EOPID D_002ADD48 = {0x2002, 0x22, {ibGet: 0x1c}, {pmfSet: {0, -1, {SetEmitterUnpositioned}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADD70
EOPID D_002ADD70 = {2, 0x22, {ibGet: 0x20}, {pmfSet: {0, -1, {SetAmbPos}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADD98
EOPID D_002ADD98 = {0x12, 1, {}, {pfnMethod: RefCallSetAmbRange}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADDC0
EOPID D_002ADDC0 = {0xa, 2, {ibGet: 0x30}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADDE8
EOPID D_002ADDE8 = {0x2097, 1, {}, {pfnMethod: RefCallStartStream}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADE10
EOPID D_002ADE10 = {0x12, 1, {}, {pfnMethod: RefCallStopStream}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADE38
EOPID D_002ADE38 = {0, 1, {}, {pfnMethod: RefCallFStreamPlaying}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADE60
EOPID D_002ADE60 = {1, 4, {pmfGet: {0, -1, {TStream}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADE88
EOPID D_002ADE88 = {1, 1, {}, {pfnMethod: RefCallDtStream}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADEB0
EOPID D_002ADEB0 = {0x12, 1, {}, {pfnMethod: RefCallIncrementCounter}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADED8
EOPID D_002ADED8 = {0x12, 1, {}, {pfnMethod: RefCallDecrementCounter}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADF00
EOPID D_002ADF00 = {0x12, 1, {}, {pfnMethod: RefCallIncrementCounterB}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADF28
EOPID D_002ADF28 = {0x12, 1, {}, {pfnMethod: RefCallDecrementCounterB}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADF50
EOPID D_002ADF50 = {0x2097, 1, {}, {pfnMethod: RefCallQueueStream}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADF78
EOPID D_002ADF78 = {0x12, 1, {}, {pfnMethod: RefCallDequeueStream}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADFA0
EOPID D_002ADFA0 = {1, 1, {}, {pfnMethod: func_00102538}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADFC8
EOPID D_002ADFC8 = {0x12, 1, {}, {pfnMethod: RefCallSetSndbankMasterVolume}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2ADFF0
EOPID D_002ADFF0 = {0x12, 1, {}, {pfnMethod: RefCallSetSndbankVolumeFactor}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE018
EOPID D_002AE018 = {0x1007, 0x122, {ibGet: 0xe0}, {pmfSet: {0, -1, {SetLightKind}}}, {pmfLoad: {0, -1, {SetLightKind}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE040
EOPID D_002AE040 = {2, 0xa2, {ibGet: 0xf0}, {pmfSet: {0, -1, {SetLightHighlightColor}}}, {ibLoad: 0xf0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE068
EOPID D_002AE068 = {1, 0xa2, {ibGet: 0x150}, {pmfSet: {0, -1, {SetLightStrength}}}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE090
EOPID D_002AE090 = {1, 0xa2, {ibGet: 0x154}, {pmfSet: {0, -1, {SetLightCone}}}, {ibLoad: 0x154}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE0B8
EOPID D_002AE0B8 = {0xa, 0xa2, {ibGet: 0x164}, {pmfSet: {0, -1, {SetLightFallOff}}}, {ibLoad: 0x164}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE0E0
EOPID D_002AE0E0 = {0, 0x92, {ibGet: 0x158}, {ibSet: 0x158}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE108
EOPID D_002AE108 = {0, 0xa2, {ibGet: 0x15c}, {pmfSet: {0, -1, {SetLightFExcludeDynamicObjects}}}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE130
EOPID D_002AE130 = {0, 0xa2, {ibGet: 0x160}, {pmfSet: {0, -1, {SetLightDynamic}}}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE158
EOPID D_002AE158 = {0x12, 1, {}, {pfnMethod: RefCallJoltCm}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE180
EOPID D_002AE180 = {0x12, 0x4001, {}, {pfnMethod: RefCallSetResetFlag}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE1A8
EOPID D_002AE1A8 = {1, 0x122, {ibGet: 0x20}, {pmfSet: {0, -1, {SetCmFov}}}, {pmfLoad: {0, -1, {SetCmFov}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE1D0
EOPID D_002AE1D0 = {1, 0x122, {ibGet: 0x24}, {pmfSet: {0, -1, {SetCmRadFovTarget}}}, {pmfLoad: {0, -1, {SetCmRadFovTarget}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE1F8
EOPID D_002AE1F8 = {0xc, 0x92, {ibGet: 0x2c}, {ibSet: 0x2c}, {ibLoad: 0x2c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE220
EOPID D_002AE220 = {1, 0x122, {ibGet: 0x4c}, {pmfSet: {0, -1, {bevy_camera_cm_14f630}}}, {pmfLoad: {0, -1, {bevy_camera_cm_14f630}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE248
EOPID D_002AE248 = {1, 0x122, {ibGet: 0x50}, {pmfSet: {0, -1, {SetCmFarClip}}}, {pmfLoad: {0, -1, {SetCmFarClip}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE270
EOPID D_002AE270 = {1, 0x122, {ibGet: 0x240}, {pmfSet: {0, -1, {SetCmNearFog}}}, {pmfLoad: {0, -1, {SetCmNearFog}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE298
EOPID D_002AE298 = {1, 0x122, {ibGet: 0x244}, {pmfSet: {0, -1, {SetCmFarFog}}}, {pmfLoad: {0, -1, {SetCmFarFog}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE2C0
EOPID D_002AE2C0 = {0xd, 0xa2, {ibGet: 0x24c}, {pmfSet: {0, -1, {SetCmRgbaFog__FP2CMP4RGBA}}}, {ibLoad: 0x24c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE2E8
EOPID D_002AE2E8 = {1, 0x122, {ibGet: 0x248}, {pmfSet: {0, -1, {SetCmUFogMax}}}, {pmfLoad: {0, -1, {SetCmUFogMax}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE310
EOPID D_002AE310 = {1, 0x122, {ibGet: 0x18}, {pmfSet: {0, -1, {SetCmMrdRatio}}}, {pmfLoad: {0, -1, {SetCmMrdRatio}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE338
EOPID D_002AE338 = {2, 0x24, {pmfGet: {0, -1, {GetCmPos}}}, {pmfSet: {0, -1, {SetCmPos}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE360
EOPID D_002AE360 = {4, 0x24, {pmfGet: {0, -1, {PmatCm}}}, {pmfSet: {0, -1, {SetCmMatOption}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE388
EOPID D_002AE388 = {2, 0x24, {pmfGet: {0, -1, {bevy_camera_cm_14f478}}}, {pmfSet: {0, -1, {SetCmEulerDegrees}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE3B0
EOPID D_002AE3B0 = {1, 0x92, {ibGet: 0x620}, {ibSet: 0x624}, {ibLoad: 0x624}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE3D8
EOPID D_002AE3D8 = {5, 0x92, {ibGet: 0xe4}, {ibSet: 0xe4}, {ibLoad: 0xe4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE400
EOPID D_002AE400 = {7, 0x124, {pmfGet: {0, -1, {GetTnStepCid}}}, {pmfSet: {0, -1, {SelectCameraZoneStep}}}, {pmfLoad: {0, -1, {SelectCameraZoneStep}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE428
EOPID D_002AE428 = {0x12, 0x400, {pfnLoad: RefCallClearCameraZoneStep}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE450
EOPID D_002AE450 = {1, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE478
EOPID D_002AE478 = {9, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE4A0
EOPID D_002AE4A0 = {0xa, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE4C8
EOPID D_002AE4C8 = {9, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE4F0
EOPID D_002AE4F0 = {0xa, 0x2092, {ibGet: 0x48}, {ibSet: 0x48}, {ibLoad: 0x48}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE518
EOPID D_002AE518 = {9, 0x2092, {ibGet: 0x30}, {ibSet: 0x30}, {ibLoad: 0x30}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE540
EOPID D_002AE540 = {0xa, 0x2092, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE568
EOPID D_002AE568 = {1, 0x2092, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE590
EOPID D_002AE590 = {1, 0x2092, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE5B8
EOPID D_002AE5B8 = {1, 0x2092, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE5E0
EOPID D_002AE5E0 = {1, 0x2092, {ibGet: 0x64}, {ibSet: 0x64}, {ibLoad: 0x64}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE608
EOPID D_002AE608 = {1, 0x2092, {ibGet: 0x68}, {ibSet: 0x68}, {ibLoad: 0x68}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE630
EOPID D_002AE630 = {1, 0x124, {pmfGet: {0, -1, {GetTnOffsetScale}}}, {pmfSet: {0, -1, {SetTnOffsetScale}}}, {pmfLoad: {0, -1, {SetTnOffsetScale}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE658
EOPID D_002AE658 = {2, 0x2092, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE680
EOPID D_002AE680 = {1, 0x2092, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE6A8
EOPID D_002AE6A8 = {1, 0x2092, {ibGet: 0x84}, {ibSet: 0x84}, {ibLoad: 0x84}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE6D0
EOPID D_002AE6D0 = {0xa, 0x2092, {ibGet: 0x88}, {ibSet: 0x88}, {ibLoad: 0x88}, {0, -1, {PtnfnFromTn}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE6F8
EOPID D_002AE6F8 = {1, 0x92, {ibGet: 0x130}, {ibSet: 0x130}, {ibLoad: 0x130}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE720
EOPID D_002AE720 = {0, 0x92, {ibGet: 0x120}, {ibSet: 0x120}, {ibLoad: 0x120}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE748
EOPID D_002AE748 = {0x100e, 0x92, {ibGet: 0x164}, {ibSet: 0x164}, {ibLoad: 0x164}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE770
EOPID D_002AE770 = {0, 0x92, {ibGet: 0x168}, {ibSet: 0x168}, {ibLoad: 0x168}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE798
EOPID D_002AE798 = {0, 0x92, {ibGet: 0x16c}, {ibSet: 0x16c}, {ibLoad: 0x16c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE7C0
EOPID D_002AE7C0 = {5, 0x92, {ibGet: 0x128}, {ibSet: 0x128}, {ibLoad: 0x128}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE7E8
EOPID D_002AE7E8 = {0, 0x92, {ibGet: 0x124}, {ibSet: 0x124}, {ibLoad: 0x124}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE810
EOPID D_002AE810 = {0x100a, 0x92, {ibGet: 0x180}, {ibSet: 0x180}, {ibLoad: 0x180}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE838
EOPID D_002AE838 = {1, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE860
EOPID D_002AE860 = {1, 0x92, {ibGet: 0x174}, {ibSet: 0x174}, {ibLoad: 0x174}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE888
EOPID D_002AE888 = {1, 0x92, {ibGet: 0x178}, {ibSet: 0x178}, {ibLoad: 0x178}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE8B0
EOPID D_002AE8B0 = {1, 0x92, {ibGet: 0x17c}, {ibSet: 0x17c}, {ibLoad: 0x17c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE8D8
EOPID D_002AE8D8 = {0, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE900
EOPID D_002AE900 = {1, 0x92, {ibGet: 0x188}, {ibSet: 0x188}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE928
EOPID D_002AE928 = {0, 0x92, {ibGet: 0x18c}, {ibSet: 0x18c}, {ibLoad: 0x18c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE950
EOPID D_002AE950 = {0x2002, 0x92, {ibGet: 0x190}, {ibSet: 0x190}, {ibLoad: 0x190}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE978
EOPID D_002AE978 = {9, 0x92, {ibGet: 0x1a0}, {ibSet: 0x1a0}, {ibLoad: 0x1a0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE9A0
EOPID D_002AE9A0 = {0xa, 0x92, {ibGet: 0x1b0}, {ibSet: 0x1b0}, {ibLoad: 0x1b0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE9C8
EOPID D_002AE9C8 = {0x100f, 2, {ibGet: 0x134}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AE9F0
EOPID D_002AE9F0 = {0x100f, 0xa2, {ibGet: 0x13c}, {pmfSet: {0, -1, {SetCameraZoneForcedState}}}, {ibLoad: 0x13c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEA18
EOPID D_002AEA18 = {0x1011, 0x92, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEA40
EOPID D_002AEA40 = {1, 0x92, {ibGet: 0xec}, {ibSet: 0xec}, {ibLoad: 0xec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEA68
EOPID D_002AEA68 = {0, 0x92, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEA90
EOPID D_002AEA90 = {6, 0x92, {ibGet: 0xf4}, {ibSet: 0xf4}, {ibLoad: 0xf4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEAB8
EOPID D_002AEAB8 = {0xa, 0x92, {ibGet: 0xec}, {ibSet: 0xec}, {ibLoad: 0xec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEAE0
EOPID D_002AEAE0 = {1, 0x92, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEB08
EOPID D_002AEB08 = {0x1053, 0x92, {ibGet: 0xf4}, {ibSet: 0xf4}, {ibLoad: 0xf4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEB30
EOPID D_002AEB30 = {2, 0x92, {ibGet: 0x240}, {ibSet: 0x240}, {ibLoad: 0x240}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEB58
EOPID D_002AEB58 = {1, 0x92, {ibGet: 0x220}, {ibSet: 0x220}, {ibLoad: 0x220}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEB80
EOPID D_002AEB80 = {1, 0x122, {ibGet: 0x1f0}, {pmfSet: {0, -1, {SetStepSpinRatio__FP4STEPf}}}, {pmfLoad: {0, -1, {SetStepSpinRatio__FP4STEPf}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEBA8
EOPID D_002AEBA8 = {1, 0x122, {ibGet: 0x260}, {pmfSet: {0, -1, {SetStepGravityRatio__FP4STEPf}}}, {pmfLoad: {0, -1, {SetStepGravityRatio__FP4STEPf}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEBD0
EOPID D_002AEBD0 = {6, 0x80, {}, {}, {ibLoad: 0x264}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEBF8
EOPID D_002AEBF8 = {0x12, 1, {}, {pfnMethod: func_00102858}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEC20
EOPID D_002AEC20 = {0, 0xa2, {ibGet: 0x204}, {pmfSet: {0, -1, {func_00203FA0}}}, {ibLoad: 0x204}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEC48
EOPID D_002AEC48 = {1, 0x22, {ibGet: 0x1a8}, {pmfSet: {0, -1, {SetStepRadTarget_thunk}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEC70
EOPID D_002AEC70 = {2, 0x12, {ibGet: 0x190}, {ibSet: 0x190}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEC98
EOPID D_002AEC98 = {0, 0x92, {ibGet: 0x298}, {ibSet: 0x298}, {ibLoad: 0x298}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AECC0
EOPID D_002AECC0 = {0, 0x92, {ibGet: 0x29c}, {ibSet: 0x29c}, {ibLoad: 0x29c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AECE8
EOPID D_002AECE8 = {0x12, 0x401, {pfnLoad: RefCallAddGuardAimOid}, {pfnMethod: RefCallAddGuardAimOidResolve}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AED10
EOPID D_002AED10 = {0x12, 0x401, {pfnLoad: RefCallClearGuardAimObjects}, {pfnMethod: RefCallClearGuardAimObjects}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AED38
EOPID D_002AED38 = {0xa, 0x2092, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AED60
EOPID D_002AED60 = {0xa, 0x2092, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AED88
EOPID D_002AED88 = {0xa, 0x2092, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEDB0
EOPID D_002AEDB0 = {1, 0x2120, {}, {pmfSet: {0, -1, {func_0020AF08}}}, {pmfLoad: {0, -1, {func_0020AF08}}}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEDD8
EOPID D_002AEDD8 = {1, 0x2092, {ibGet: 0x68}, {ibSet: 0x68}, {ibLoad: 0x68}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEE00
EOPID D_002AEE00 = {0, 0x2092, {ibGet: 0x78}, {ibSet: 0x78}, {ibLoad: 0x78}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEE28
EOPID D_002AEE28 = {0, 0x2092, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEE50
EOPID D_002AEE50 = {0, 0x2092, {ibGet: 0xa8}, {ibSet: 0xa8}, {ibLoad: 0xa8}, {0, -1, {PloEnsureGuardAimObject}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEE78
EOPID D_002AEE78 = {0x12, 0x401, {pfnLoad: RefCallUseGuardAnimation}, {pfnMethod: RefCallUseGuardAnimationImmediate}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEEA0
EOPID D_002AEEA0 = {0x12, 0x401, {pfnLoad: func_00102C38}, {pfnMethod: func_00102D30}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEEC8
EOPID D_002AEEC8 = {0x12, 0x401, {pfnLoad: func_00102E28}, {pfnMethod: func_00102F38}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEEF0
EOPID D_002AEEF0 = {0x12, 0x401, {pfnLoad: func_00103048}, {pfnMethod: func_00103100}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEF18
EOPID D_002AEF18 = {0x12, 0x401, {pfnLoad: func_001031B8}, {pfnMethod: func_00103270}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEF40
EOPID D_002AEF40 = {0x12, 0x401, {pfnLoad: func_00103328}, {pfnMethod: func_001033E0}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEF68
EOPID D_002AEF68 = {0x1011, 0x92, {ibGet: 0x350}, {ibSet: 0x350}, {ibLoad: 0x350}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEF90
EOPID D_002AEF90 = {0x1011, 0x92, {ibGet: 0x354}, {ibSet: 0x354}, {ibLoad: 0x354}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEFB8
EOPID D_002AEFB8 = {0x1011, 0x92, {ibGet: 0x358}, {ibSet: 0x358}, {ibLoad: 0x358}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AEFE0
EOPID D_002AEFE0 = {5, 0x124, {pmfGet: {0, -1, {func_00206458}}}, {pmfSet: {0, -1, {func_00206488}}}, {pmfLoad: {0, -1, {func_00206488}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF008
EOPID D_002AF008 = {5, 0x124, {pmfGet: {0, -1, {func_002064A0}}}, {pmfSet: {0, -1, {func_002064C0}}}, {pmfLoad: {0, -1, {func_002064C0}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF030
EOPID D_002AF030 = {5, 0x92, {ibGet: 0x338}, {ibSet: 0x338}, {ibLoad: 0x338}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF058
EOPID D_002AF058 = {5, 0x92, {ibGet: 0x33c}, {ibSet: 0x33c}, {ibLoad: 0x33c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF080
EOPID D_002AF080 = {5, 0x92, {ibGet: 0x340}, {ibSet: 0x340}, {ibLoad: 0x340}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF0A8
EOPID D_002AF0A8 = {5, 0x92, {ibGet: 0x340}, {ibSet: 0x340}, {ibLoad: 0x340}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF0D0
EOPID D_002AF0D0 = {5, 0x92, {ibGet: 0x344}, {ibSet: 0x344}, {ibLoad: 0x344}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF0F8
EOPID D_002AF0F8 = {0x206d, 0x92, {ibGet: 0x348}, {ibSet: 0x348}, {ibLoad: 0x348}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF120
EOPID D_002AF120 = {0x2002, 0x22, {ibGet: 0x38c}, {pmfSet: {0, -1, {SetGuardCurrentTarget}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF148
EOPID D_002AF148 = {0x12, 1, {}, {pfnMethod: RefCallAddGuardSensedObject}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF170
EOPID D_002AF170 = {0x12, 0x401, {pfnLoad: RefCallAddGuardPriorityClass}, {pfnMethod: RefCallAddGuardPriorityClass}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF198
EOPID D_002AF198 = {0x12, 0x401, {pfnLoad: RefCallRemoveGuardPriorityClass}, {pfnMethod: RefCallRemoveGuardPriorityClass}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF1C0
EOPID D_002AF1C0 = {0x12, 0x401, {pfnLoad: func_00103630}, {pfnMethod: func_00103630}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF1E8
EOPID D_002AF1E8 = {0x12, 1, {}, {pfnMethod: RefCallRemoveGuardSensedObject}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF210
EOPID D_002AF210 = {0x12, 1, {}, {pfnMethod: RefCallClearGuardSensing}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF238
EOPID D_002AF238 = {0x12, 0x401, {pfnLoad: RefCallAddGuardIgnoredClass}, {pfnMethod: RefCallAddGuardIgnoredClass}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF260
EOPID D_002AF260 = {0x12, 0x401, {pfnLoad: RefCallRemoveGuardIgnoredClass}, {pfnMethod: RefCallRemoveGuardIgnoredClass}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF288
EOPID D_002AF288 = {0x12, 0x401, {pfnLoad: RefCallClearGuardIgnoredClasses}, {pfnMethod: RefCallClearGuardIgnoredClasses}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF2B0
EOPID D_002AF2B0 = {0x12, 0x401, {pfnLoad: RefCallAddGuardClassFilter}, {pfnMethod: RefCallAddGuardClassFilter}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF2D8
EOPID D_002AF2D8 = {0x12, 0x401, {pfnLoad: RefCallRemoveGuardClassFilter}, {pfnMethod: RefCallRemoveGuardClassFilter}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF300
EOPID D_002AF300 = {0x12, 0x401, {pfnLoad: RefCallClearGuardClassFilters}, {pfnMethod: RefCallClearGuardClassFilters}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF328
EOPID D_002AF328 = {0x2071, 0xa2, {ibGet: 0x2e8}, {pmfSet: {0, -1, {SetGuardIdleVariant}}}, {ibLoad: 0x2e8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF350
EOPID D_002AF350 = {0xa, 0x92, {ibGet: 0x2cc}, {ibSet: 0x2cc}, {ibLoad: 0x2cc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF378
EOPID D_002AF378 = {0xa, 0x92, {ibGet: 0x2d4}, {ibSet: 0x2d4}, {ibLoad: 0x2d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF3A0
EOPID D_002AF3A0 = {5, 0x92, {ibGet: 0x3d8}, {ibSet: 0x3d8}, {ibLoad: 0x3d8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF3C8
EOPID D_002AF3C8 = {2, 0x92, {ibGet: 0x3e0}, {ibSet: 0x3e0}, {ibLoad: 0x3e0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF3F0
EOPID D_002AF3F0 = {0x9010, 4, {pmfGet: {0, -1, {RefGuardSgsList}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF418
EOPID D_002AF418 = {0, 1, {}, {pfnMethod: RefCallFIsGuardInSgs}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF440
EOPID D_002AF440 = {0, 0x92, {ibGet: 0xf38}, {ibSet: 0xf38}, {ibLoad: 0xf38}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF468
EOPID D_002AF468 = {0, 0x92, {ibGet: 0xe64}, {ibSet: 0xe64}, {ibLoad: 0xe64}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF490
EOPID D_002AF490 = {0x2075, 0x92, {ibGet: 0xe60}, {ibSet: 0xe60}, {ibLoad: 0xe60}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF4B8
EOPID D_002AF4B8 = {0xa, 0x92, {ibGet: 0xe7c}, {ibSet: 0xe7c}, {ibLoad: 0xe7c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF4E0
EOPID D_002AF4E0 = {0, 0x92, {ibGet: 0x364}, {ibSet: 0x364}, {ibLoad: 0x364}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF508
EOPID D_002AF508 = {0xa, 0x92, {ibGet: 0x370}, {ibSet: 0x370}, {ibLoad: 0x370}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF530
EOPID D_002AF530 = {1, 0x92, {ibGet: 0x378}, {ibSet: 0x378}, {ibLoad: 0x378}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF558
EOPID D_002AF558 = {0, 0x92, {ibGet: 0x37c}, {ibSet: 0x37c}, {ibLoad: 0x37c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF580
EOPID D_002AF580 = {0xa, 0x92, {ibGet: 0x380}, {ibSet: 0x380}, {ibLoad: 0x380}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF5A8
EOPID D_002AF5A8 = {1, 0x92, {ibGet: 0x388}, {ibSet: 0x388}, {ibLoad: 0x388}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF5D0
EOPID D_002AF5D0 = {0xa, 0x92, {ibGet: 0x368}, {ibSet: 0x368}, {ibLoad: 0x368}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF5F8
EOPID D_002AF5F8 = {0, 0x12, {ibGet: 0x4a0}, {ibSet: 0x4a0}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF620
EOPID D_002AF620 = {1, 0x92, {ibGet: 0x314}, {ibSet: 0x314}, {ibLoad: 0x314}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF648
EOPID D_002AF648 = {1, 0x92, {ibGet: 0x318}, {ibSet: 0x318}, {ibLoad: 0x318}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF670
EOPID D_002AF670 = {5, 0x92, {ibGet: 0xe84}, {ibSet: 0xe84}, {ibLoad: 0xe84}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF698
EOPID D_002AF698 = {5, 0x92, {ibGet: 0xe88}, {ibSet: 0xe88}, {ibLoad: 0xe88}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF6C0
EOPID D_002AF6C0 = {0xa, 0x92, {ibGet: 0x31c}, {ibSet: 0x31c}, {ibLoad: 0x31c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF6E8
EOPID D_002AF6E8 = {0xa, 0x92, {ibGet: 0x324}, {ibSet: 0x324}, {ibLoad: 0x324}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF710
EOPID D_002AF710 = {0xa, 0x92, {ibGet: 0xf48}, {ibSet: 0xf48}, {ibLoad: 0xf48}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF738
EOPID D_002AF738 = {0xa, 0x92, {ibGet: 0xf50}, {ibSet: 0xf50}, {ibLoad: 0xf50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF760
EOPID D_002AF760 = {0xa, 0x92, {ibGet: 0xf58}, {ibSet: 0xf58}, {ibLoad: 0xf58}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF788
EOPID D_002AF788 = {0x2011, 0x120, {}, {pmfSet: {0, -1, {func_0020A518}}}, {pmfLoad: {0, -1, {func_0020A518}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF7B0
EOPID D_002AF7B0 = {0x12, 1, {}, {pfnMethod: RefCallSetGuardRefLists}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF7D8
EOPID D_002AF7D8 = {0x2016, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF800
EOPID D_002AF800 = {0x2016, 0x92, {ibGet: 0x3f4}, {ibSet: 0x3f4}, {ibLoad: 0x3f4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF828
EOPID D_002AF828 = {0x2016, 0x92, {ibGet: 0x3f8}, {ibSet: 0x3f8}, {ibLoad: 0x3f8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF850
EOPID D_002AF850 = {0x2063, 0x92, {ibGet: 0x494}, {ibSet: 0x494}, {ibLoad: 0x494}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF878
EOPID D_002AF878 = {0, 0x92, {ibGet: 0x490}, {ibSet: 0x490}, {ibLoad: 0x490}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF8A0
EOPID D_002AF8A0 = {0x12, 0x401, {pfnLoad: func_00103C18}, {pfnMethod: func_00103C18}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF8C8
EOPID D_002AF8C8 = {0x12, 0x401, {pfnLoad: func_00103CA0}, {pfnMethod: func_00103CA0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF8F0
EOPID D_002AF8F0 = {0x12, 0x401, {pfnLoad: func_00103D28}, {pfnMethod: func_00103D28}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF918
EOPID D_002AF918 = {0x8006, 4, {pmfGet: {0, -1, {RefGuardQueuedActions}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF940
EOPID D_002AF940 = {0x1016, 0x2092, {ibGet: 0xf8}, {ibSet: 0xf8}, {ibLoad: 0xf8}, {0, -1, {GetGuardSensor}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF968
EOPID D_002AF968 = {0, 0x2092, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {0, -1, {GetGuardSensor}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF990
EOPID D_002AF990 = {0, 0x2092, {ibGet: 0xf4}, {ibSet: 0xf4}, {ibLoad: 0xf4}, {0, -1, {GetGuardSensor}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF9B8
EOPID D_002AF9B8 = {0x2016, 0x124, {pmfGet: {0, -1, {GetGuardSensorVolume}}}, {pmfSet: {0, -1, {SetGuardSensorVolume}}}, {pmfLoad: {0, -1, {SetGuardSensorVolume}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AF9E0
EOPID D_002AF9E0 = {0x2016, 0x124, {pmfGet: {0, -1, {func_00259D70}}}, {pmfSet: {0, -1, {func_00259D48}}}, {pmfLoad: {0, -1, {func_00259D48}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFA08
EOPID D_002AFA08 = {0x12, 1, {}, {pfnMethod: func_00103DB0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFA30
EOPID D_002AFA30 = {0x12, 1, {}, {pfnMethod: func_00103E38}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFA58
EOPID D_002AFA58 = {0, 1, {}, {pfnMethod: func_00103EC0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFA80
EOPID D_002AFA80 = {0, 0x92, {ibGet: 0xf30}, {ibSet: 0xf30}, {ibLoad: 0xf30}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFAA8
EOPID D_002AFAA8 = {0, 0x92, {ibGet: 0xf34}, {ibSet: 0xf34}, {ibLoad: 0xf34}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFAD0
EOPID D_002AFAD0 = {0x12, 1, {}, {pfnMethod: RefCallSetGuardGotoTarget}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFAF8
EOPID D_002AFAF8 = {0x1047, 0x92, {ibGet: 0xe68}, {ibSet: 0xe68}, {ibLoad: 0xe68}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFB20
EOPID D_002AFB20 = {0, 0x92, {ibGet: 0xf40}, {ibSet: 0xf40}, {ibLoad: 0xf40}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFB48
EOPID D_002AFB48 = {0x2003, 0x92, {ibGet: 0xf90}, {ibSet: 0xf90}, {ibLoad: 0xf90}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFB70
EOPID D_002AFB70 = {5, 4, {pmfGet: {0, -1, {CHitClingingGuard}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFB98
EOPID D_002AFB98 = {0x2003, 0x92, {ibGet: 0xe74}, {ibSet: 0xe74}, {ibLoad: 0xe74}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFBC0
EOPID D_002AFBC0 = {0x1062, 0x92, {ibGet: 0xe78}, {ibSet: 0xe78}, {ibLoad: 0xe78}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFBE8
EOPID D_002AFBE8 = {0xa, 0x92, {ibGet: 0xe6c}, {ibSet: 0xe6c}, {ibLoad: 0xe6c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFC10
EOPID D_002AFC10 = {0x12, 1, {}, {pfnMethod: func_00103FE8}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFC38
EOPID D_002AFC38 = {0x2024, 0x92, {ibGet: 0xfec}, {ibSet: 0xfec}, {ibLoad: 0xfec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFC60
EOPID D_002AFC60 = {0, 0x92, {ibGet: 0x334}, {ibSet: 0x334}, {ibLoad: 0x334}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFC88
EOPID D_002AFC88 = {0, 0x92, {ibGet: 0x3d0}, {ibSet: 0x3d0}, {ibLoad: 0x3d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFCB0
EOPID D_002AFCB0 = {0x12, 1, {}, {pfnMethod: RefCallSetGuardSensorLoState}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFCD8
EOPID D_002AFCD8 = {0x106b, 1, {}, {pfnMethod: RefPchzFriendlyFromWidOwner}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFD00
EOPID D_002AFD00 = {0, 0x12, {ibGet: 0xfc8}, {ibSet: 0xfc8}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFD28
EOPID D_002AFD28 = {0x2002, 0x12, {ibGet: 0xfcc}, {ibSet: 0xfcc}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFD50
EOPID D_002AFD50 = {0, 0x92, {ibGet: 0x4a4}, {ibSet: 0x4a4}, {ibLoad: 0x4a4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFD78
EOPID D_002AFD78 = {5, 0x92, {ibGet: 0x3f0}, {ibSet: 0x3f0}, {ibLoad: 0x3f0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFDA0
EOPID D_002AFDA0 = {0, 0x92, {ibGet: 0x3d4}, {ibSet: 0x3d4}, {ibLoad: 0x3d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFDC8
EOPID D_002AFDC8 = {0x106f, 0x92, {ibGet: 0x1000}, {ibSet: 0x1000}, {ibLoad: 0x1000}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFDF0
EOPID D_002AFDF0 = {0x1016, 0x92, {ibGet: 0xf8}, {ibSet: 0xf8}, {ibLoad: 0xf8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFE18
EOPID D_002AFE18 = {0, 0x92, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFE40
EOPID D_002AFE40 = {0, 0x92, {ibGet: 0xf4}, {ibSet: 0xf4}, {ibLoad: 0xf4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFE68
EOPID D_002AFE68 = {0x2016, 0x92, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFE90
EOPID D_002AFE90 = {0x2016, 0x92, {ibGet: 0xec}, {ibSet: 0xec}, {ibLoad: 0xec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFEB8
EOPID D_002AFEB8 = {0x106b, 1, {}, {pfnMethod: RefCallNNextSensorState}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFEE0
EOPID D_002AFEE0 = {0x2002, 0x92, {ibGet: 0xe0}, {ibSet: 0xe0}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFF08
EOPID D_002AFF08 = {0x2002, 0x120, {}, {pmfSet: {0, -1, {AddSensorLo}}}, {pmfLoad: {0, -1, {AddSensorLo}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFF30
EOPID D_002AFF30 = {0x2002, 0x120, {}, {pmfSet: {0, -1, {RemoveSensorLo}}}, {pmfLoad: {0, -1, {RemoveSensorLo}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFF58
EOPID D_002AFF58 = {0x12, 1, {}, {pfnMethod: RefCallSetSensorLoState}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFF80
EOPID D_002AFF80 = {0x106b, 1, {}, {pfnMethod: RefPchzFriendlyFromWid}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFFA8
EOPID D_002AFFA8 = {0xa, 0x92, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFFD0
EOPID D_002AFFD0 = {0xa, 0x92, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2AFFF8 (D_002AFFF8 and D_002B0000: Splat cut the record at a false label)
EOPID D_002AFFF8 = {0xa, 0x92, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0020
EOPID D_002B0020 = {1, 0x120, {}, {pmfSet: {0, -1, {func_0020AF08}}}, {pmfLoad: {0, -1, {func_0020AF08}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0048
EOPID D_002B0048 = {1, 0x92, {ibGet: 0x68}, {ibSet: 0x68}, {ibLoad: 0x68}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0070
EOPID D_002B0070 = {0, 0x92, {ibGet: 0x78}, {ibSet: 0x78}, {ibLoad: 0x78}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0098
EOPID D_002B0098 = {0, 0x92, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B00C0
EOPID D_002B00C0 = {1, 0x92, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B00E8
EOPID D_002B00E8 = {0, 0x92, {ibGet: 0x74}, {ibSet: 0x74}, {ibLoad: 0x74}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0110
EOPID D_002B0110 = {0x12, 0x401, {pfnLoad: func_00104350}, {pfnMethod: func_00104350}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0138
EOPID D_002B0138 = {0, 0x92, {ibGet: 0xa8}, {ibSet: 0xa8}, {ibLoad: 0xa8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0160
EOPID D_002B0160 = {0x12, 0x401, {pfnLoad: func_00104408}, {pfnMethod: func_001044B0}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0188
EOPID D_002B0188 = {0x12, 0x401, {pfnLoad: func_00104558}, {pfnMethod: func_00104638}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B01B0
EOPID D_002B01B0 = {0, 1, {}, {pfnMethod: RefCallFVolumeContainsPoint}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B01D8
EOPID D_002B01D8 = {0, 1, {}, {pfnMethod: RefCallCheckSphere}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0200
EOPID D_002B0200 = {0x2088, 1, {}, {pfnMethod: RefPsmaApplySm}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0228
EOPID D_002B0228 = {0x2088, 1, {}, {pfnMethod: RefCallApplyWithFilter}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0250
EOPID D_002B0250 = {0x12, 0x400, {pfnLoad: func_001049B0}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0278
EOPID D_002B0278 = {0x2030, 2, {ibGet: 0x28}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B02A0
EOPID D_002B02A0 = {6, 0x24, {pmfGet: {0, -1, {GetSmaGoal}}}, {pmfSet: {0, -1, {SetSmaGoal__FP3SMA3OID}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B02C8
EOPID D_002B02C8 = {0x12, 1, {}, {pfnMethod: RefCallSetSmaGoalIfReachable}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B02F0
EOPID D_002B02F0 = {1, 1, {}, {pfnMethod: RefCallTimeToGoal}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0318
EOPID D_002B0318 = {6, 4, {pmfGet: {0, -1, {GetSmaCur}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0340
EOPID D_002B0340 = {6, 4, {pmfGet: {0, -1, {OidSmaState}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0368
EOPID D_002B0368 = {1, 0x22, {ibGet: 0x44}, {pmfSet: {0, -1, {SetSmaSvt}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0390
EOPID D_002B0390 = {0x2086, 2, {ibGet: 0x30}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B03B8
EOPID D_002B03B8 = {0x12, 1, {}, {pfnMethod: RefCallSnapSmaToGoal}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B03E0
EOPID D_002B03E0 = {0x12, 1, {}, {pfnMethod: bevy_game_fields_104bf8}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0408
EOPID D_002B0408 = {0x206f, 2, {ibGet: 0x24}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0430
EOPID D_002B0430 = {0x1054, 0x22, {ibGet: 0x48}, {pmfSet: {0, -1, {SetSmaMask}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0458
EOPID D_002B0458 = {1, 0x92, {ibGet: 0x15c}, {ibSet: 0x15c}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0480
EOPID D_002B0480 = {1, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B04A8
EOPID D_002B04A8 = {0x1018, 0x92, {ibGet: 0x150}, {ibSet: 0x150}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B04D0
EOPID D_002B04D0 = {0x1019, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B04F8
EOPID D_002B04F8 = {0, 0x92, {ibGet: 0x164}, {ibSet: 0x164}, {ibLoad: 0x164}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0520
EOPID D_002B0520 = {1, 0x92, {ibGet: 0x16c}, {ibSet: 0x16c}, {ibLoad: 0x16c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0548
EOPID D_002B0548 = {0x12, 1, {}, {pfnMethod: RefCallPrime}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0570
EOPID D_002B0570 = {0x12, 0x4001, {}, {pfnMethod: RefCallDetonateBomb}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0598
EOPID D_002B0598 = {0x1011, 0x92, {ibGet: 0x1ec}, {ibSet: 0x1ec}, {ibLoad: 0x1ec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B05C0
EOPID D_002B05C0 = {1, 0x92, {ibGet: 0x158}, {ibSet: 0x158}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B05E8
EOPID D_002B05E8 = {0, 0x82, {ibGet: 0x1f4}, {}, {ibLoad: 0x1f4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0610
EOPID D_002B0610 = {0x201e, 0x92, {ibGet: 0x168}, {ibSet: 0x168}, {ibLoad: 0x168}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0638
EOPID D_002B0638 = {5, 0x92, {ibGet: 0x1f0}, {ibSet: 0x1f0}, {ibLoad: 0x1f0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0660
EOPID D_002B0660 = {0, 0x92, {ibGet: 0x1e0}, {ibSet: 0x1e0}, {ibLoad: 0x1e0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0688
EOPID D_002B0688 = {0x2002, 0x22, {ibGet: 0x200}, {pmfSet: {0, -1, {InferExpl}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B06B0
EOPID D_002B06B0 = {0, 0x92, {ibGet: 0x1e4}, {ibSet: 0x1e4}, {ibLoad: 0x1e4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B06D8
EOPID D_002B06D8 = {0x2030, 2, {ibGet: 0x1e8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0700
EOPID D_002B0700 = {0x2002, 0x12, {ibGet: 0x210}, {ibSet: 0x210}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0728
EOPID D_002B0728 = {2, 0x12, {ibGet: 0x220}, {ibSet: 0x220}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0750
EOPID D_002B0750 = {0, 0x92, {ibGet: 0x264}, {ibSet: 0x264}, {ibLoad: 0x264}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0778
EOPID D_002B0778 = {0x12, 0x400, {pfnLoad: func_00104D70}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B07A0
EOPID D_002B07A0 = {0x12, 0x400, {pfnLoad: func_00104DF8}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B07C8
EOPID D_002B07C8 = {0x12, 1, {}, {pfnMethod: func_00104E80}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B07F0
EOPID D_002B07F0 = {1, 0x92, {ibGet: 0x260}, {ibSet: 0x260}, {ibLoad: 0x260}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0818
EOPID D_002B0818 = {1, 0x92, {ibGet: 0x26c}, {ibSet: 0x26c}, {ibLoad: 0x26c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0840
EOPID D_002B0840 = {1, 0x92, {ibGet: 0x274}, {ibSet: 0x274}, {ibLoad: 0x274}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0868
EOPID D_002B0868 = {1, 0x92, {ibGet: 0x270}, {ibSet: 0x270}, {ibLoad: 0x270}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0890
EOPID D_002B0890 = {1, 0x92, {ibGet: 0x270}, {ibSet: 0x270}, {ibLoad: 0x270}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B08B8
EOPID D_002B08B8 = {1, 0x92, {ibGet: 0x274}, {ibSet: 0x274}, {ibLoad: 0x274}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B08E0
EOPID D_002B08E0 = {2, 0x92, {ibGet: 0x280}, {ibSet: 0x280}, {ibLoad: 0x280}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0908
EOPID D_002B0908 = {0x101a, 0x82, {ibGet: 0x2a8}, {}, {ibLoad: 0x2a8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0930
EOPID D_002B0930 = {0x2013, 0x92, {ibGet: 0x2f4}, {ibSet: 0x2f4}, {ibLoad: 0x2f4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0958
EOPID D_002B0958 = {0x12, 0x400, {pfnLoad: RefCallAddButtonAseg}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0980
EOPID D_002B0980 = {0x12, 0x400, {pfnLoad: func_00104FE8}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B09A8
EOPID D_002B09A8 = {0x2030, 0x120, {}, {pmfSet: {0, -1, {AddButtonPushLo}}}, {pmfLoad: {0, -1, {AddButtonPushLo}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B09D0
EOPID D_002B09D0 = {7, 0x120, {}, {pmfSet: {0, -1, {AddButtonPushClass}}}, {pmfLoad: {0, -1, {AddButtonPushClass}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B09F8
EOPID D_002B09F8 = {1, 0x92, {ibGet: 0x1e8}, {ibSet: 0x1e8}, {ibLoad: 0x1e8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0A20
EOPID D_002B0A20 = {1, 0x92, {ibGet: 0x1dc}, {ibSet: 0x1dc}, {ibLoad: 0x1dc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0A48
EOPID D_002B0A48 = {0, 0x92, {ibGet: 0x1ec}, {ibSet: 0x1ec}, {ibLoad: 0x1ec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0A70
EOPID D_002B0A70 = {0, 0x92, {ibGet: 0x1f0}, {ibSet: 0x1f0}, {ibLoad: 0x1f0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0A98
EOPID D_002B0A98 = {0, 0x92, {ibGet: 0x1f4}, {ibSet: 0x1f4}, {ibLoad: 0x1f4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0AC0
EOPID D_002B0AC0 = {0x12, 0x401, {pfnLoad: RefCallSetButtonRsmg}, {pfnMethod: RefCallSetButtonRsmg}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0AE8
EOPID D_002B0AE8 = {0x12, 0x401, {pfnLoad: func_00105158}, {pfnMethod: func_00105158}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0B10
EOPID D_002B0B10 = {0x101b, 0x22, {ibGet: 0x1e0}, {pmfSet: {0, -1, {SetButtonButtons}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0B38
EOPID D_002B0B38 = {0x2030, 2, {ibGet: 0x2f8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0B60
EOPID D_002B0B60 = {0x12, 0x4001, {}, {pfnMethod: RefCallTriggerButton}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0B88
EOPID D_002B0B88 = {0x12, 0x4001, {}, {pfnMethod: RefCallUntriggerButton}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0BB0
EOPID D_002B0BB0 = {0x12, 0x400, {pfnLoad: func_001052F0}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0BD8
EOPID D_002B0BD8 = {0x12, 0x400, {pfnLoad: func_00105398}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0C00
EOPID D_002B0C00 = {0x2002, 0x120, {}, {pmfSet: {0, -1, {AddVolbtnPushLo}}}, {pmfLoad: {0, -1, {AddVolbtnPushLo}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0C28
EOPID D_002B0C28 = {7, 0x120, {}, {pmfSet: {0, -1, {AddVolbtnPushClass}}}, {pmfLoad: {0, -1, {AddVolbtnPushClass}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0C50
EOPID D_002B0C50 = {1, 0x92, {ibGet: 0x1c8}, {ibSet: 0x1c8}, {ibLoad: 0x1c8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0C78
EOPID D_002B0C78 = {1, 0x92, {ibGet: 0x1bc}, {ibSet: 0x1bc}, {ibLoad: 0x1bc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0CA0
EOPID D_002B0CA0 = {0, 0x92, {ibGet: 0x1cc}, {ibSet: 0x1cc}, {ibLoad: 0x1cc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0CC8
EOPID D_002B0CC8 = {0, 0x92, {ibGet: 0x1d0}, {ibSet: 0x1d0}, {ibLoad: 0x1d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0CF0
EOPID D_002B0CF0 = {0, 0x92, {ibGet: 0x1d4}, {ibSet: 0x1d4}, {ibLoad: 0x1d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0D18
EOPID D_002B0D18 = {0x12, 0x401, {pfnLoad: RefCallSetVolbtnRsmg}, {pfnMethod: RefCallSetVolbtnRsmg}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0D40
EOPID D_002B0D40 = {0x12, 0x401, {pfnLoad: func_00105508}, {pfnMethod: func_00105508}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0D68
EOPID D_002B0D68 = {0x2072, 0x92, {ibGet: 0x1dc}, {ibSet: 0x1dc}, {ibLoad: 0x1dc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0D90
EOPID D_002B0D90 = {0x101b, 0x22, {ibGet: 0x1c0}, {pmfSet: {0, -1, {SetVolbtnButtons}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0DB8
EOPID D_002B0DB8 = {0, 0x82, {ibGet: 0x2c8}, {}, {ibLoad: 0x2c8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0DE0
EOPID D_002B0DE0 = {0xa002, 4, {pmfGet: {0, -1, {FGetVolbtnPushObjectsWithinList}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0E08
EOPID D_002B0E08 = {0x12, 0x4001, {}, {pfnMethod: RefCallTriggerVolbtn}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0E30
EOPID D_002B0E30 = {0x12, 0x4001, {}, {pfnMethod: RefCallUntriggerVolbtn}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0E58
EOPID D_002B0E58 = {0x2002, 2, {ibGet: 0x1d8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0E80
EOPID D_002B0E80 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {AddLaserFilterOid}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0EA8
EOPID D_002B0EA8 = {7, 0x100, {}, {}, {pmfLoad: {0, -1, {AddLaserFilterCid}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0ED0
EOPID D_002B0ED0 = {0x2030, 0x92, {ibGet: 0x190}, {ibSet: 0x190}, {ibLoad: 0x190}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0EF8
EOPID D_002B0EF8 = {0x2030, 0x92, {ibGet: 0x194}, {ibSet: 0x194}, {ibLoad: 0x194}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0F20
EOPID D_002B0F20 = {0x2030, 0x92, {ibGet: 0x1a0}, {ibSet: 0x1a0}, {ibLoad: 0x1a0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0F48
EOPID D_002B0F48 = {0x2030, 0x92, {ibGet: 0x1b0}, {ibSet: 0x1b0}, {ibLoad: 0x1b0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0F70
EOPID D_002B0F70 = {1, 0x92, {ibGet: 0x1c0}, {ibSet: 0x1c0}, {ibLoad: 0x1c0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0F98
EOPID D_002B0F98 = {0x12, 0x400, {pfnLoad: RefCallAddBeam}, {}, {cArg: 0xa}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0FC0
EOPID D_002B0FC0 = {0x12, 0x400, {pfnLoad: RefCallAddBarrierObject}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B0FE8
EOPID D_002B0FE8 = {0x12, 0x400, {pfnLoad: RefCallAddBarrierClass}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1010
EOPID D_002B1010 = {0, 0x82, {ibGet: 0x178}, {}, {ibLoad: 0x178}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1038
EOPID D_002B1038 = {0x2030, 2, {ibGet: 0x17c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1060
EOPID D_002B1060 = {0x2002, 0x92, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1088
EOPID D_002B1088 = {2, 0x92, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B10B0
EOPID D_002B10B0 = {9, 0x92, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B10D8
EOPID D_002B10D8 = {0xa, 0x92, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1100
EOPID D_002B1100 = {9, 0x92, {ibGet: 0x90}, {ibSet: 0x90}, {ibLoad: 0x90}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1128
EOPID D_002B1128 = {0xa, 0x92, {ibGet: 0xa0}, {ibSet: 0xa0}, {ibLoad: 0xa0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1150
EOPID D_002B1150 = {0xa, 0x92, {ibGet: 0xa8}, {ibSet: 0xa8}, {ibLoad: 0xa8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1178
EOPID D_002B1178 = {1, 0x92, {ibGet: 0xb0}, {ibSet: 0xb0}, {ibLoad: 0xb0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B11A0
EOPID D_002B11A0 = {0x12, 1, {}, {pfnMethod: func_001058F0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B11C8
EOPID D_002B11C8 = {5, 0x122, {ibGet: 0xf4}, {pmfSet: {0, -1, {SetEffectSpawnerLimit}}}, {pmfLoad: {0, -1, {SetEffectSpawnerLimit}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B11F0
EOPID D_002B11F0 = {0, 0x122, {ibGet: 0x114}, {pmfSet: {0, -1, {SetEffectSpawnerTriggered}}}, {pmfLoad: {0, -1, {SetEffectSpawnerTriggered}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1218
EOPID D_002B1218 = {0x1025, 0x2092, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {0, -1, {MarkEffectSpawnerChanged}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1240
EOPID D_002B1240 = {0xa, 0x2092, {ibGet: 0xf8}, {ibSet: 0xf8}, {ibLoad: 0xf8}, {0, -1, {MarkEffectSpawnerChanged}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1268
EOPID D_002B1268 = {1, 0x2092, {ibGet: 0x110}, {ibSet: 0x110}, {ibLoad: 0x110}, {0, -1, {MarkEffectSpawnerChanged}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1290
EOPID D_002B1290 = {1, 0x2092, {ibGet: 0x104}, {ibSet: 0x104}, {ibLoad: 0x104}, {0, -1, {MarkEffectSpawnerChanged}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B12B8
EOPID D_002B12B8 = {0xa, 0x2092, {ibGet: 0x108}, {ibSet: 0x108}, {ibLoad: 0x108}, {0, -1, {MarkEffectSpawnerChanged}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B12E0
EOPID D_002B12E0 = {0, 0x82, {ibGet: 0x100}, {}, {ibLoad: 0x100}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1308
EOPID D_002B1308 = {6, 0x82, {ibGet: 0x118}, {}, {ibLoad: 0x118}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1330
EOPID D_002B1330 = {0x12, 1, {}, {pfnMethod: func_00105978}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1358
EOPID D_002B1358 = {0x12, 1, {}, {pfnMethod: RefCallPauseForever}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1380
EOPID D_002B1380 = {0x12, 1, {}, {pfnMethod: RefCallUnpause}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B13A8
EOPID D_002B13A8 = {0, 4, {pmfGet: {0, -1, {IsEffectSpawnerHeld}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B13D0
EOPID D_002B13D0 = {0x1021, 0x104, {pmfGet: {0, -1, {GetEmitterEmitpk}}}, {}, {pmfLoad: {0, -1, {SetEmitterEmitpk}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B13F8
EOPID D_002B13F8 = {0x1022, 0x104, {pmfGet: {0, -1, {GetEmitterEmitok}}}, {}, {pmfLoad: {0, -1, {SetEmitterEmitok}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1420
EOPID D_002B1420 = {2, 0x2082, {ibGet: 0x20}, {}, {ibLoad: 0x20}, {0, -1, {PemitpointEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1448
EOPID D_002B1448 = {2, 0x2082, {}, {}, {}, {0, -1, {PemitboxEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1470
EOPID D_002B1470 = {2, 0x2082, {ibGet: 0x10}, {}, {ibLoad: 0x10}, {0, -1, {PemitboxEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1498
EOPID D_002B1498 = {6, 0x2082, {ibGet: 0x20}, {}, {ibLoad: 0x20}, {0, -1, {PemitcurveEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B14C0
EOPID D_002B14C0 = {6, 0x2082, {ibGet: 0x20}, {}, {ibLoad: 0x20}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B14E8
EOPID D_002B14E8 = {0x12, 0x400, {pfnLoad: RefCallAddSwFocusFollower}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1510
EOPID D_002B1510 = {0x1023, 0x2082, {ibGet: 0x14}, {}, {ibLoad: 0x14}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1538
EOPID D_002B1538 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1560
EOPID D_002B1560 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1588
EOPID D_002B1588 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B15B0
EOPID D_002B15B0 = {0xa, 0x2092, {ibGet: 0x24}, {ibSet: 0x24}, {ibLoad: 0x24}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B15D8
EOPID D_002B15D8 = {0x1024, 0x2092, {ibGet: 0x18}, {ibSet: 0x18}, {ibLoad: 0x18}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1600
EOPID D_002B1600 = {0xa, 0x2092, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1628
EOPID D_002B1628 = {1, 0x2092, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1650
EOPID D_002B1650 = {2, 0x2092, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1678
EOPID D_002B1678 = {1, 0x2092, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B16A0
EOPID D_002B16A0 = {1, 0x2092, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B16C8
EOPID D_002B16C8 = {2, 0x2092, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B16F0
EOPID D_002B16F0 = {0xa, 0x2092, {ibGet: 0x90}, {ibSet: 0x90}, {ibLoad: 0x90}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1718
EOPID D_002B1718 = {5, 0x2092, {ibGet: 0x84}, {ibSet: 0x84}, {ibLoad: 0x84}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1740
EOPID D_002B1740 = {1, 0x2092, {ibGet: 0x88}, {ibSet: 0x88}, {ibLoad: 0x88}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1768
EOPID D_002B1768 = {1, 0x2092, {ibGet: 0x8c}, {ibSet: 0x8c}, {ibLoad: 0x8c}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1790
EOPID D_002B1790 = {0xa, 0x2092, {ibGet: 0x98}, {ibSet: 0x98}, {ibLoad: 0x98}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B17B8
EOPID D_002B17B8 = {0xa, 0x2092, {ibGet: 0xa0}, {ibSet: 0xa0}, {ibLoad: 0xa0}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B17E0
EOPID D_002B17E0 = {9, 0x2092, {ibGet: 0xb0}, {ibSet: 0xb0}, {ibLoad: 0xb0}, {0, -1, {PemitbEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1808
EOPID D_002B1808 = {0x101c, 0x104, {pmfGet: {0, -1, {GetEmitterRipt}}}, {}, {pmfLoad: {0, -1, {SetEmitterRipt}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1830
EOPID D_002B1830 = {0x101d, 0x2082, {ibGet: 4}, {}, {ibLoad: 4}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1858
EOPID D_002B1858 = {6, 0x2082, {ibGet: 8}, {}, {ibLoad: 8}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1880
EOPID D_002B1880 = {6, 0x2082, {ibGet: 0xc}, {}, {ibLoad: 0xc}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B18A8
EOPID D_002B18A8 = {6, 0x2082, {ibGet: 0x10}, {}, {ibLoad: 0x10}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B18D0
EOPID D_002B18D0 = {1, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B18F8
EOPID D_002B18F8 = {0xa, 0x2092, {ibGet: 0x18}, {ibSet: 0x18}, {ibLoad: 0x18}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1920
EOPID D_002B1920 = {9, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {PemitripEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1948
EOPID D_002B1948 = {6, 0x2082, {}, {}, {}, {0, -1, {PvEmitripEnsureEmitterRipt2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1970
EOPID D_002B1970 = {1, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PvEmitripEnsureEmitterRipt2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1998
EOPID D_002B1998 = {0, 0x2092, {}, {}, {}, {0, -1, {PvEmitripEnsureEmitterRipt3}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B19C0
EOPID D_002B19C0 = {1, 0x2092, {}, {}, {}, {0, -1, {PvEmitripEnsureEmitterRipt8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B19E8
EOPID D_002B19E8 = {1, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PvEmitripEnsureEmitterRipt8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1A10
EOPID D_002B1A10 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PvEmitripEnsureEmitterRipt8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1A38
EOPID D_002B1A38 = {0x101f, 0x124, {pmfGet: {0, -1, {GetEmitterBlipmk}}}, {pmfSet: {0, -1, {SetEmitterBlipmk}}}, {pmfLoad: {0, -1, {SetEmitterBlipmk}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1A60
EOPID D_002B1A60 = {0x101e, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PemitblipEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1A88
EOPID D_002B1A88 = {0, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PemitblipEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1AB0
EOPID D_002B1AB0 = {6, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PemitblipEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1AD8
EOPID D_002B1AD8 = {6, 0x2082, {ibGet: 0x14}, {}, {ibLoad: 0x14}, {0, -1, {PemitblipEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1B00
EOPID D_002B1B00 = {1, 0x2092, {ibGet: 0x18}, {ibSet: 0x18}, {ibLoad: 0x18}, {0, -1, {PemitblipEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1B28
EOPID D_002B1B28 = {9, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {PemitblipEnsureEmitter}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1B50
EOPID D_002B1B50 = {0x1020, 0x2092, {}, {}, {}, {0, -1, {PvEmitblipEnsureEmitterBlipmk2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1B78
EOPID D_002B1B78 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PvEmitblipEnsureEmitterBlipmk2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1BA0
EOPID D_002B1BA0 = {0xa, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PvEmitblipEnsureEmitterBlipmk2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1BC8
EOPID D_002B1BC8 = {1, 0x2092, {}, {}, {}, {0, -1, {PvEmitblipEnsureEmitterBlipmk1}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1BF0
EOPID D_002B1BF0 = {0x12, 0x4001, {}, {pfnMethod: RefCallSendEmptyMessage}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1C18
EOPID D_002B1C18 = {0x12, 1, {}, {pfnMethod: RefCallExplodeOvr}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1C40
EOPID D_002B1C40 = {0x1022, 0x104, {pmfGet: {0, -1, {GetSuvEmitok}}}, {}, {pmfLoad: {0, -1, {SetSuvSuvs}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1C68
EOPID D_002B1C68 = {2, 0x2082, {ibGet: 0x20}, {}, {ibLoad: 0x20}, {0, -1, {PemitpointEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1C90
EOPID D_002B1C90 = {2, 0x2082, {}, {}, {}, {0, -1, {PemitboxEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1CB8
EOPID D_002B1CB8 = {2, 0x2082, {ibGet: 0x10}, {}, {ibLoad: 0x10}, {0, -1, {PemitboxEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1CE0
EOPID D_002B1CE0 = {6, 0x2082, {ibGet: 0x20}, {}, {ibLoad: 0x20}, {0, -1, {PemitcurveEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1D08
EOPID D_002B1D08 = {6, 0x2082, {ibGet: 0x20}, {}, {ibLoad: 0x20}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1D30
EOPID D_002B1D30 = {0x1023, 0x2082, {ibGet: 0x14}, {}, {ibLoad: 0x14}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1D58
EOPID D_002B1D58 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1D80
EOPID D_002B1D80 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1DA8
EOPID D_002B1DA8 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1DD0
EOPID D_002B1DD0 = {0xa, 0x2092, {ibGet: 0x24}, {ibSet: 0x24}, {ibLoad: 0x24}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1DF8
EOPID D_002B1DF8 = {0x1024, 0x2092, {ibGet: 0x18}, {ibSet: 0x18}, {ibLoad: 0x18}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1E20
EOPID D_002B1E20 = {0xa, 0x2092, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1E48
EOPID D_002B1E48 = {1, 0x2092, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1E70
EOPID D_002B1E70 = {0xa, 0x2092, {ibGet: 0x90}, {ibSet: 0x90}, {ibLoad: 0x90}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1E98
EOPID D_002B1E98 = {5, 0x2092, {ibGet: 0x84}, {ibSet: 0x84}, {ibLoad: 0x84}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1EC0
EOPID D_002B1EC0 = {1, 0x2092, {ibGet: 0x88}, {ibSet: 0x88}, {ibLoad: 0x88}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1EE8
EOPID D_002B1EE8 = {0xa, 0x2092, {ibGet: 0x98}, {ibSet: 0x98}, {ibLoad: 0x98}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1F10
EOPID D_002B1F10 = {0x101c, 0x104, {pmfGet: {0, -1, {GetSuvRipt}}}, {}, {pmfLoad: {0, -1, {SetSuvRipt}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1F38
EOPID D_002B1F38 = {0xa, 0x92, {ibGet: 0xf4}, {ibSet: 0xf4}, {ibLoad: 0xf4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1F60
EOPID D_002B1F60 = {0, 0x92, {ibGet: 0xfc}, {ibSet: 0xfc}, {ibLoad: 0xfc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1F88
EOPID D_002B1F88 = {0x1021, 0x104, {pmfGet: {0, -1, {GetSuvEmitpk}}}, {}, {pmfLoad: {0, -1, {SetSuvSuvgk}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1FB0
EOPID D_002B1FB0 = {2, 0x2092, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B1FD8
EOPID D_002B1FD8 = {1, 0x2092, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2000
EOPID D_002B2000 = {1, 0x2092, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2028
EOPID D_002B2028 = {2, 0x2092, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2050
EOPID D_002B2050 = {1, 0x2092, {ibGet: 0x8c}, {ibSet: 0x8c}, {ibLoad: 0x8c}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2078
EOPID D_002B2078 = {0xa, 0x2092, {ibGet: 0xa0}, {ibSet: 0xa0}, {ibLoad: 0xa0}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B20A0
EOPID D_002B20A0 = {9, 0x2092, {ibGet: 0xb0}, {ibSet: 0xb0}, {ibLoad: 0xb0}, {0, -1, {PemitbEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B20C8
EOPID D_002B20C8 = {0x101d, 0x2082, {ibGet: 4}, {}, {ibLoad: 4}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B20F0
EOPID D_002B20F0 = {6, 0x2082, {ibGet: 8}, {}, {ibLoad: 8}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2118
EOPID D_002B2118 = {6, 0x2082, {ibGet: 0xc}, {}, {ibLoad: 0xc}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2140
EOPID D_002B2140 = {6, 0x2082, {ibGet: 0x10}, {}, {ibLoad: 0x10}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2168
EOPID D_002B2168 = {1, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2190
EOPID D_002B2190 = {0xa, 0x2092, {ibGet: 0x18}, {ibSet: 0x18}, {ibLoad: 0x18}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B21B8
EOPID D_002B21B8 = {9, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {PemitripEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B21E0
EOPID D_002B21E0 = {6, 0x2082, {}, {}, {}, {0, -1, {PvEmitripEnsureSuvRipt2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2208
EOPID D_002B2208 = {1, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PvEmitripEnsureSuvRipt2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2230
EOPID D_002B2230 = {0, 0x2092, {}, {}, {}, {0, -1, {PvEmitripEnsureSuvRipt3}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2258
EOPID D_002B2258 = {1, 0x2092, {}, {}, {}, {0, -1, {PvEmitripEnsureSuvRipt8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2280
EOPID D_002B2280 = {1, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PvEmitripEnsureSuvRipt8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B22A8
EOPID D_002B22A8 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PvEmitripEnsureSuvRipt8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B22D0
EOPID D_002B22D0 = {0x101f, 0x124, {pmfGet: {0, -1, {GetSuvBlipmk}}}, {pmfSet: {0, -1, {SetSuvBlipmk}}}, {pmfLoad: {0, -1, {SetSuvBlipmk}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B22F8
EOPID D_002B22F8 = {0x101e, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PemitblipEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2320
EOPID D_002B2320 = {0, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PemitblipEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2348
EOPID D_002B2348 = {6, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PemitblipEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2370
EOPID D_002B2370 = {6, 0x2082, {ibGet: 0x14}, {}, {ibLoad: 0x14}, {0, -1, {PemitblipEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2398
EOPID D_002B2398 = {1, 0x2092, {ibGet: 0x18}, {ibSet: 0x18}, {ibLoad: 0x18}, {0, -1, {PemitblipEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B23C0
EOPID D_002B23C0 = {9, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {PemitblipEnsureSuv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B23E8
EOPID D_002B23E8 = {0x1020, 0x2092, {}, {}, {}, {0, -1, {PvEmitblipEnsureSuvBlipmk2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2410
EOPID D_002B2410 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PvEmitblipEnsureSuvBlipmk2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2438
EOPID D_002B2438 = {0xa, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PvEmitblipEnsureSuvBlipmk2}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2460
EOPID D_002B2460 = {1, 0x2092, {}, {}, {}, {0, -1, {PvEmitblipEnsureSuvBlipmk1}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2488
EOPID D_002B2488 = {0xe, 0x2092, {}, {}, {}, {0, -1, {GetOrCreateSoundParams}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B24B0
EOPID D_002B24B0 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {GetOrCreateSoundParams}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B24D8
EOPID D_002B24D8 = {1, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {GetOrCreateSoundParams}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2500
EOPID D_002B2500 = {1, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {GetOrCreateSoundParams}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2528
EOPID D_002B2528 = {1, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {GetOrCreateSoundParams}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2550
EOPID D_002B2550 = {0x12, 1, {}, {pfnMethod: func_00105CD0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2578
EOPID D_002B2578 = {0x12, 0x401, {pfnLoad: bevy_classes_c2cf880_105d58}, {pfnMethod: bevy_classes_c2cf880_105d58}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B25A0
EOPID D_002B25A0 = {0x12, 0x401, {pfnLoad: func_00105DE0}, {pfnMethod: func_00105DE0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B25C8
EOPID D_002B25C8 = {0x12, 0x401, {pfnLoad: func_00105E70}, {pfnMethod: func_00105E70}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B25F0
EOPID D_002B25F0 = {0x12, 0x401, {pfnLoad: func_00105F00}, {pfnMethod: func_00105F00}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2618
EOPID D_002B2618 = {0x12, 0x401, {pfnLoad: func_00105F88}, {pfnMethod: func_00105F88}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2640
EOPID D_002B2640 = {0x12, 0x401, {pfnLoad: RefCallAddScriptPause}, {pfnMethod: RefCallAddScriptPause}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2668
EOPID D_002B2668 = {0x12, 0x401, {pfnLoad: func_00106098}, {pfnMethod: func_00106098}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2690
EOPID D_002B2690 = {0x12, 0x401, {pfnLoad: RefCallAddScriptGoto}, {pfnMethod: RefCallAddScriptGoto}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B26B8
EOPID D_002B26B8 = {0x12, 0x401, {pfnLoad: RefCallAddScriptAseg}, {pfnMethod: RefCallAddScriptAseg}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B26E0
EOPID D_002B26E0 = {0x12, 0x401, {pfnLoad: RefCallAddScriptLabel}, {pfnMethod: RefCallAddScriptLabel}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2708
EOPID D_002B2708 = {0x12, 0x401, {pfnLoad: RefCallAddScriptJump}, {pfnMethod: RefCallAddScriptJump}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2730
EOPID D_002B2730 = {0x12, 0x401, {pfnLoad: func_001063A0}, {pfnMethod: func_001063A0}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2758
EOPID D_002B2758 = {0x12, 0x401, {pfnLoad: func_00106448}, {pfnMethod: func_00106448}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2780
EOPID D_002B2780 = {0x12, 0x401, {pfnLoad: func_001064C0}, {pfnMethod: func_001064C0}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B27A8
EOPID D_002B27A8 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B27D0
EOPID D_002B27D0 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B27F8
EOPID D_002B27F8 = {0x12, 0x401, {pfnLoad: func_00106538}, {pfnMethod: func_00106538}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2820
EOPID D_002B2820 = {0x12, 0x401, {pfnLoad: func_001065E0}, {pfnMethod: func_001065E0}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2848
EOPID D_002B2848 = {0x12, 1, {}, {pfnMethod: RefCallStartJsg}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2870
EOPID D_002B2870 = {0x12, 0x4001, {}, {pfnMethod: RefCallStartJsgFocus}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2898
EOPID D_002B2898 = {0x12, 1, {}, {pfnMethod: RefCallStopJsg}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B28C0
EOPID D_002B28C0 = {0, 4, {pmfGet: {0, -1, {FIsJsgActive}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B28E8
EOPID D_002B28E8 = {0x12, 1, {}, {pfnMethod: RefCallAddSeqSignal}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2910
EOPID D_002B2910 = {0x12, 1, {}, {pfnMethod: RefCallClearSeqSignal}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2938
EOPID D_002B2938 = {0, 1, {}, {pfnMethod: RefCallFSeqSignal}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2960
EOPID D_002B2960 = {0x2002, 2, {ibGet: 0x6c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2988
EOPID D_002B2988 = {0x12, 1, {}, {pfnMethod: RefCallClearSignals}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B29B0
EOPID D_002B29B0 = {5, 0x102, {ibGet: 0x58}, {}, {pmfLoad: {0, -1, {func_001E01C8}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B29D8
EOPID D_002B29D8 = {0x12, 1, {}, {pfnMethod: RefCallClearJsg}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2A00
EOPID D_002B2A00 = {0x2002, 0x24, {pmfGet: {0, -1, {func_001E0128}}}, {pmfSet: {0, -1, {func_001E0158}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2A28
EOPID D_002B2A28 = {0x12, 0x401, {pfnLoad: RefCallAddJsgContext}, {pfnMethod: RefCallAddJsgContext}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2A50
EOPID D_002B2A50 = {0x12, 0x401, {pfnLoad: RefCallEndThread}, {pfnMethod: RefCallEndThread}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2A78
EOPID D_002B2A78 = {0x12, 0x401, {pfnLoad: RefCallDestroyThread}, {pfnMethod: RefCallDestroyThread}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2AA0
EOPID D_002B2AA0 = {0x12, 0x401, {pfnLoad: RefCallSync}, {pfnMethod: RefCallSync}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2AC8
EOPID D_002B2AC8 = {0x12, 0x401, {pfnLoad: RefCallWait}, {pfnMethod: RefCallWait}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2AF0
EOPID D_002B2AF0 = {0x12, 0x401, {pfnLoad: RefCallSignalSequence}, {pfnMethod: RefCallSignalSequence}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2B18
EOPID D_002B2B18 = {0x12, 0x401, {pfnLoad: RefCallUntriggerSequence}, {pfnMethod: RefCallUntriggerSequence}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2B40
EOPID D_002B2B40 = {0x12, 0x401, {pfnLoad: RefCallSetPlayer}, {pfnMethod: RefCallSetPlayer}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2B68
EOPID D_002B2B68 = {0x12, 0x401, {pfnLoad: RefCallSetActor}, {pfnMethod: RefCallSetActor}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2B90
EOPID D_002B2B90 = {0x12, 0x401, {pfnLoad: RefCallCallSplice}, {pfnMethod: RefCallCallSplice}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2BB8
EOPID D_002B2BB8 = {0x12, 0x401, {pfnLoad: RefCallCallAnimation}, {pfnMethod: RefCallCallAnimation}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2BE0
EOPID D_002B2BE0 = {0x12, 0x401, {pfnLoad: RefCallCallSequence}, {pfnMethod: RefCallCallSequence}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2C08
EOPID D_002B2C08 = {0x12, 0x401, {pfnLoad: RefCallSetContext}, {pfnMethod: RefCallSetContext}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2C30
EOPID D_002B2C30 = {0x12, 0x401, {pfnLoad: RefCallSetSmGoal}, {pfnMethod: RefCallSetSmGoal}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2C58
EOPID D_002B2C58 = {0x12, 0x401, {pfnLoad: RefCallShowSwf}, {pfnMethod: RefCallShowSwf}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2C80
EOPID D_002B2C80 = {0x12, 0x401, {pfnLoad: RefCallHideSwf}, {pfnMethod: RefCallHideSwf}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2CA8
EOPID D_002B2CA8 = {0x12, 0x401, {pfnLoad: RefCallSetClockSpeed}, {pfnMethod: RefCallSetClockSpeed}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2CD0
EOPID D_002B2CD0 = {0x12, 0x401, {pfnLoad: RefCallAddTaskRequest}, {pfnMethod: RefCallAddTaskRequest}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2CF8
EOPID D_002B2CF8 = {0x12, 0x401, {pfnLoad: RefCallHandsOff}, {pfnMethod: RefCallHandsOff}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2D20
EOPID D_002B2D20 = {0x12, 0x401, {pfnLoad: RefCallLabel}, {pfnMethod: RefCallLabel}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2D48
EOPID D_002B2D48 = {0x12, 0x401, {pfnLoad: RefCallSeek}, {pfnMethod: RefCallSeek}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2D70
EOPID D_002B2D70 = {0x12, 0x401, {pfnLoad: func_00107728}, {pfnMethod: func_00107728}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2D98
EOPID D_002B2D98 = {0x12, 0x401, {pfnLoad: RefCallCut}, {pfnMethod: RefCallCut}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2DC0
EOPID D_002B2DC0 = {0x12, 0x401, {pfnLoad: RefCallCutCamera}, {pfnMethod: RefCallCutCamera}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2DE8
EOPID D_002B2DE8 = {0x12, 0x401, {pfnLoad: RefCallSetTunnel}, {pfnMethod: RefCallSetTunnel}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2E10
EOPID D_002B2E10 = {0x12, 0x401, {pfnLoad: RefCallSetFocus}, {pfnMethod: RefCallSetFocus}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2E38
EOPID D_002B2E38 = {0x12, 0x401, {pfnLoad: RefCallClimb}, {pfnMethod: RefCallClimb}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2E60
EOPID D_002B2E60 = {0x12, 0x401, {pfnLoad: RefCallUnhide}, {pfnMethod: RefCallUnhide}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2E88
EOPID D_002B2E88 = {0x12, 0x401, {pfnLoad: RefCallDamage}, {pfnMethod: RefCallDamage}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2EB0
EOPID D_002B2EB0 = {0x12, 0x401, {pfnLoad: RefCallReach}, {pfnMethod: RefCallReach}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2ED8
EOPID D_002B2ED8 = {0x12, 0x401, {pfnLoad: RefCallToss}, {pfnMethod: RefCallToss}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2F00
EOPID D_002B2F00 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent1F}, {pfnMethod: RefAddJsgEvent1F}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2F28
EOPID D_002B2F28 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent20}, {pfnMethod: RefAddJsgEvent20}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2F50
EOPID D_002B2F50 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent21}, {pfnMethod: RefAddJsgEvent21}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2F78
EOPID D_002B2F78 = {0x12, 0x401, {pfnLoad: RefCallCatch}, {pfnMethod: RefCallCatch}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2FA0
EOPID D_002B2FA0 = {0x12, 0x401, {pfnLoad: RefCallPause}, {pfnMethod: RefCallPause}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2FC8
EOPID D_002B2FC8 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent24_Flag}, {pfnMethod: RefAddJsgEvent24_Flag}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B2FF0
EOPID D_002B2FF0 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent24_NoFlag}, {pfnMethod: RefAddJsgEvent24_NoFlag}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3018
EOPID D_002B3018 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent25}, {pfnMethod: RefAddJsgEvent25}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3040
EOPID D_002B3040 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent26}, {pfnMethod: RefAddJsgEvent26}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3068
EOPID D_002B3068 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent27}, {pfnMethod: RefAddJsgEvent27}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3090
EOPID D_002B3090 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent28}, {pfnMethod: RefAddJsgEvent28}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B30B8
EOPID D_002B30B8 = {0x12, 0x401, {pfnLoad: RefCallCrawl}, {pfnMethod: RefCallCrawl}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B30E0
EOPID D_002B30E0 = {0x12, 0x401, {pfnLoad: RefCallJump}, {pfnMethod: RefCallJump}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3108
EOPID D_002B3108 = {0x12, 0x401, {pfnLoad: RefAddJsgEvent2B}, {pfnMethod: RefAddJsgEvent2B}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3130
EOPID D_002B3130 = {0x12, 0x401, {pfnLoad: RefCallAddObject}, {pfnMethod: RefCallAddObject}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3158
EOPID D_002B3158 = {0x12, 0x401, {pfnLoad: RefCallRemoveObject}, {pfnMethod: RefCallRemoveObject}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3180
EOPID D_002B3180 = {0x12, 0x401, {pfnLoad: RefCallAddGeom}, {pfnMethod: RefCallAddGeom}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B31A8
EOPID D_002B31A8 = {0x12, 0x401, {pfnLoad: RefCallRemoveGeom}, {pfnMethod: RefCallRemoveGeom}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B31D0
EOPID D_002B31D0 = {0x12, 0x401, {pfnLoad: RefCallAddPhys}, {pfnMethod: RefCallAddPhys}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B31F8
EOPID D_002B31F8 = {0x12, 0x401, {pfnLoad: RefCallRemovePhys}, {pfnMethod: RefCallRemovePhys}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3220
EOPID D_002B3220 = {0x12, 0x401, {pfnLoad: RefCallJolt}, {pfnMethod: RefCallJolt}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3248
EOPID D_002B3248 = {0x12, 0x401, {pfnLoad: RefCallRumble}, {pfnMethod: RefCallRumble}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3270
EOPID D_002B3270 = {0x12, 0x401, {pfnLoad: RefCallExplode}, {pfnMethod: RefCallExplode}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3298
EOPID D_002B3298 = {0x12, 0x401, {pfnLoad: RefCallSetEyes}, {pfnMethod: RefCallSetEyes}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B32C0
EOPID D_002B32C0 = {0x12, 0x401, {pfnLoad: RefCallSoundEffect}, {pfnMethod: RefCallSoundEffect}, {cArg: 7}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B32E8
EOPID D_002B32E8 = {0x12, 0x401, {pfnLoad: RefCallStopSoundEffect}, {pfnMethod: RefCallStopSoundEffect}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3310
EOPID D_002B3310 = {0x12, 0x401, {pfnLoad: RefCallConfrontCamera}, {pfnMethod: RefCallConfrontCamera}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3338
EOPID D_002B3338 = {0x12, 0x401, {pfnLoad: RefCallEndConfrontCamera}, {pfnMethod: RefCallEndConfrontCamera}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3360
EOPID D_002B3360 = {0x12, 0x401, {pfnLoad: RefCallRevokeConfrontCamera}, {pfnMethod: RefCallRevokeConfrontCamera}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3388
EOPID D_002B3388 = {0x12, 0x401, {pfnLoad: RefCallShowBinoc}, {pfnMethod: RefCallShowBinoc}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B33B0
EOPID D_002B33B0 = {0x12, 0x401, {pfnLoad: RefCallHideBinoc}, {pfnMethod: RefCallHideBinoc}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B33D8
EOPID D_002B33D8 = {0x12, 0x401, {pfnLoad: RefCallBinocAnchor}, {pfnMethod: RefCallBinocAnchor}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3400
EOPID D_002B3400 = {0x12, 0x401, {pfnLoad: RefCallBinocFocus}, {pfnMethod: RefCallBinocFocus}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3428
EOPID D_002B3428 = {0x12, 0x401, {pfnLoad: RefCallBinocPos}, {pfnMethod: RefCallBinocPos}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3450
EOPID D_002B3450 = {0x12, 0x401, {pfnLoad: RefCallBinocZoom}, {pfnMethod: RefCallBinocZoom}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3478
EOPID D_002B3478 = {0x12, 0x401, {pfnLoad: RefCallBinocCut}, {pfnMethod: RefCallBinocCut}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B34A0
EOPID D_002B34A0 = {0x12, 0x401, {pfnLoad: RefCallWaitForButton}, {pfnMethod: RefCallWaitForButton}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B34C8
EOPID D_002B34C8 = {0x12, 0x401, {pfnLoad: RefCallAddJsgKind43}, {pfnMethod: RefCallAddJsgKind43}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B34F0
EOPID D_002B34F0 = {0x12, 0x401, {pfnLoad: RefCallAddJsgKind44}, {pfnMethod: RefCallAddJsgKind44}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3518
EOPID D_002B3518 = {0x12, 0x401, {pfnLoad: RefCallVoice}, {pfnMethod: RefCallVoice}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3540
EOPID D_002B3540 = {0x12, 0x401, {pfnLoad: RefCallAddJsgKind46}, {pfnMethod: RefCallAddJsgKind46}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3568
EOPID D_002B3568 = {0x12, 0x401, {pfnLoad: RefCallGesture}, {pfnMethod: RefCallGesture}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3590
EOPID D_002B3590 = {0x12, 0x401, {pfnLoad: RefCallEndGesture}, {pfnMethod: RefCallEndGesture}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B35B8
EOPID D_002B35B8 = {0x12, 0x401, {pfnLoad: RefCallSetDanceState}, {pfnMethod: RefCallSetDanceState}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B35E0
EOPID D_002B35E0 = {0x12, 0x401, {pfnLoad: RefCallDanceMove}, {pfnMethod: RefCallDanceMove}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3608
EOPID D_002B3608 = {0x12, 0x401, {pfnLoad: RefCallDanceInterlude}, {pfnMethod: RefCallDanceInterlude}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3630
EOPID D_002B3630 = {0x12, 0x401, {pfnLoad: RefCallApplyMusic}, {pfnMethod: RefCallApplyMusic}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3658
EOPID D_002B3658 = {0x12, 0x401, {pfnLoad: RefCallRetractMusic}, {pfnMethod: RefCallRetractMusic}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3680
EOPID D_002B3680 = {0x12, 0x401, {pfnLoad: RefCallWaitForMusic}, {pfnMethod: RefCallWaitForMusic}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B36A8
EOPID D_002B36A8 = {0x12, 0x401, {pfnLoad: RefCallLift}, {pfnMethod: RefCallLift}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B36D0
EOPID D_002B36D0 = {0x12, 0x401, {pfnLoad: RefCallTakeOutBomb}, {pfnMethod: RefCallTakeOutBomb}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B36F8
EOPID D_002B36F8 = {0x12, 0x401, {pfnLoad: RefCallDropBomb}, {pfnMethod: RefCallDropBomb}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3720
EOPID D_002B3720 = {0x12, 0x401, {pfnLoad: RefCallWaitForVoice}, {pfnMethod: RefCallWaitForVoice}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3748
EOPID D_002B3748 = {0x12, 0x401, {pfnLoad: RefCallShowBrief}, {pfnMethod: RefCallShowBrief}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3770
EOPID D_002B3770 = {0x12, 0x401, {pfnLoad: RefCallHideBrief}, {pfnMethod: RefCallHideBrief}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3798
EOPID D_002B3798 = {0x12, 0x401, {pfnLoad: RefCallPlayGuardScript}, {pfnMethod: RefCallPlayGuardScript}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B37C0
EOPID D_002B37C0 = {0x12, 0x401, {pfnLoad: RefCallRetractGuardScript}, {pfnMethod: RefCallRetractGuardScript}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B37E8
EOPID D_002B37E8 = {0x12, 0x401, {pfnLoad: RefCallAddSeqRecord57}, {pfnMethod: RefCallAddSeqRecord57}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3810
EOPID D_002B3810 = {0x12, 0x401, {pfnLoad: RefCallAddSeqRecord58}, {pfnMethod: RefCallAddSeqRecord58}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3838
EOPID D_002B3838 = {0x12, 0x401, {pfnLoad: RefCallAddSeqRecord59}, {pfnMethod: RefCallAddSeqRecord59}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3860
EOPID D_002B3860 = {0x12, 0x401, {pfnLoad: RefCallAddSeqRecord5a}, {pfnMethod: RefCallAddSeqRecord5a}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3888
EOPID D_002B3888 = {0x2002, 0x92, {ibGet: 0x420}, {ibSet: 0x420}, {ibLoad: 0x420}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B38B0
EOPID D_002B38B0 = {1, 0x92, {ibGet: 0x424}, {ibSet: 0x424}, {ibLoad: 0x424}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B38D8
EOPID D_002B38D8 = {1, 0x92, {ibGet: 0x103c}, {ibSet: 0x103c}, {ibLoad: 0x103c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3900
EOPID D_002B3900 = {2, 0x92, {ibGet: 0x3b0}, {ibSet: 0x3b0}, {ibLoad: 0x3b0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3928
EOPID D_002B3928 = {1, 0x92, {ibGet: 0x3c8}, {ibSet: 0x3c8}, {ibLoad: 0x3c8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3950
EOPID D_002B3950 = {0xa, 0x92, {ibGet: 0x3cc}, {ibSet: 0x3cc}, {ibLoad: 0x3cc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3978
EOPID D_002B3978 = {1, 0x92, {ibGet: 0x3d4}, {ibSet: 0x3d4}, {ibLoad: 0x3d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B39A0
EOPID D_002B39A0 = {0xa, 0x92, {ibGet: 0x3d8}, {ibSet: 0x3d8}, {ibLoad: 0x3d8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B39C8
EOPID D_002B39C8 = {0, 0x92, {ibGet: 0x10f0}, {ibSet: 0x10f0}, {ibLoad: 0x10f0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B39F0
EOPID D_002B39F0 = {5, 0x92, {ibGet: 0xdfc}, {ibSet: 0xdfc}, {ibLoad: 0xdfc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3A18
EOPID D_002B3A18 = {5, 0x24, {pmfGet: {0, -1, {GetJtHealth}}}, {pmfSet: {0, -1, {SetJtHealth}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3A40
EOPID D_002B3A40 = {5, 0x92, {ibGet: 0x1300}, {ibSet: 0x1300}, {ibLoad: 0x1300}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3A68
EOPID D_002B3A68 = {5, 0x24, {pmfGet: {0, -1, {GetJtPower}}}, {pmfSet: {0, -1, {SetJtPower}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3A90
EOPID D_002B3A90 = {0x12, 1, {}, {pfnMethod: RefCallLaunchJtToTarget}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3AB8
EOPID D_002B3AB8 = {0x12, 1, {}, {pfnMethod: RefCallSetJtAttach5}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3AE0
EOPID D_002B3AE0 = {0, 1, {}, {pfnMethod: RefCallFCanJtThrowCarry}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3B08
EOPID D_002B3B08 = {0x12, 1, {}, {pfnMethod: RefCallSetJtScriptGoal}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3B30
EOPID D_002B3B30 = {0x12, 1, {}, {pfnMethod: RefCallStartJtCarry}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3B58
EOPID D_002B3B58 = {0, 1, {}, {pfnMethod: func_0010AA90}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3B80
EOPID D_002B3B80 = {0x12, 1, {}, {pfnMethod: RefCallSetJtAttach9}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3BA8
EOPID D_002B3BA8 = {0, 1, {}, {pfnMethod: func_0010AB88}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3BD0
EOPID D_002B3BD0 = {0x12, 1, {}, {pfnMethod: RefCallSetJtCarryTarget}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3BF8
EOPID D_002B3BF8 = {0x12, 1, {}, {pfnMethod: RefCallPutDownJtCarry}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3C20
EOPID D_002B3C20 = {0x2030, 2, {ibGet: 0x9a0}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3C48
EOPID D_002B3C48 = {0x12, 1, {}, {pfnMethod: RefCallSetJtAttachC_1424e0}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3C70
EOPID D_002B3C70 = {0, 1, {}, {pfnMethod: func_0010ADB8}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3C98
EOPID D_002B3C98 = {0x12, 1, {}, {pfnMethod: RefSetJtLookLimits}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3CC0
EOPID D_002B3CC0 = {0x12, 1, {}, {pfnMethod: RefSetJtLookTargetHeld}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3CE8
EOPID D_002B3CE8 = {0x12, 1, {}, {pfnMethod: RefReleaseJtLookHold}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3D10
EOPID D_002B3D10 = {0xa, 0x92, {ibGet: 0x1138}, {ibSet: 0x1138}, {ibLoad: 0x1138}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3D38
EOPID D_002B3D38 = {0xa, 0x92, {ibGet: 0x1140}, {ibSet: 0x1140}, {ibLoad: 0x1140}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3D60
EOPID D_002B3D60 = {0, 0x12, {ibGet: 0x1104}, {ibSet: 0x1104}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3D88
EOPID D_002B3D88 = {2, 0x12, {ibGet: 0x1110}, {ibSet: 0x1110}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3DB0
EOPID D_002B3DB0 = {0x12, 1, {}, {pfnMethod: bevy_game_methods_cls_10b028}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3DD8; slot 89 through CallJtSlot89
EOPID D_002B3DD8 = {0x1057, 4, {pmfGet: {0, -1, {(void (*)())CallJtSlot89}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3E00
EOPID D_002B3E00 = {0x2067, 2, {ibGet: 0x11a8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3E28
EOPID D_002B3E28 = {0x12, 1, {}, {pfnMethod: RefGiveJtLoot}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3E50
EOPID D_002B3E50 = {0x12, 1, {}, {pfnMethod: RefDropJtLoot}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3E78
EOPID D_002B3E78 = {0x12, 1, {}, {pfnMethod: RefDeliverJtLoot}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3EA0
EOPID D_002B3EA0 = {0x2038, 2, {ibGet: 0x10dc}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3EC8
EOPID D_002B3EC8 = {0x1053, 2, {ibGet: 0x10e4}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3EF0
EOPID D_002B3EF0 = {0, 0x92, {ibGet: 0x11ac}, {ibSet: 0x11ac}, {ibLoad: 0x11ac}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3F18
EOPID D_002B3F18 = {0, 4, {pmfGet: {0, -1, {bevy_player_p4_144068}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3F40
EOPID D_002B3F40 = {0x12, 0x401, {pfnLoad: RefCallSetJtCarryLaunch}, {pfnMethod: RefCallSetJtCarryLaunch}, {cArg: 7}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3F68
EOPID D_002B3F68 = {0, 0x92, {ibGet: 0x12f0}, {ibSet: 0x12f0}, {ibLoad: 0x12f0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3F90
EOPID D_002B3F90 = {0, 4, {pmfGet: {0, -1, {bevy_player_p15_binoc_active}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3FB8
EOPID D_002B3FB8 = {0, 4, {pmfGet: {0, -1, {func_001443E8}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B3FE0
EOPID D_002B3FE0 = {0, 4, {pmfGet: {0, -1, {func_001443F8}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4008
EOPID D_002B4008 = {0, 4, {pmfGet: {0, -1, {func_00144408}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4030
EOPID D_002B4030 = {0x12, 0x401, {pfnLoad: RefSetJtPipeHandFoot}, {pfnMethod: RefSetJtPipeHandFoot}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4058
EOPID D_002B4058 = {0x12, 1, {}, {pfnMethod: RefEquipJtGadget}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4080
EOPID D_002B4080 = {5, 1, {}, {pfnMethod: RefIslotJtGadget}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B40A8
EOPID D_002B40A8 = {0x12, 1, {}, {pfnMethod: func_0010B510}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B40D0
EOPID D_002B40D0 = {0x12, 1, {}, {pfnMethod: func_0010B598}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B40F8
EOPID D_002B40F8 = {0x12, 0x401, {pfnLoad: func_0010B618}, {pfnMethod: func_0010B618}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4120
EOPID D_002B4120 = {0x12, 0x401, {pfnLoad: RefSetJtRideOffset}, {pfnMethod: RefSetJtRideOffset}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4148
EOPID D_002B4148 = {0x2030, 2, {ibGet: 0x1bcc}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4170
EOPID D_002B4170 = {0x105c, 0x92, {ibGet: 0x16d8}, {ibSet: 0x16d8}, {ibLoad: 0x16d8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4198
EOPID D_002B4198 = {0, 0x92, {ibGet: 0x1818}, {ibSet: 0x1818}, {ibLoad: 0x1818}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B41C0
EOPID D_002B41C0 = {0, 0x92, {ibGet: 0x181c}, {ibSet: 0x181c}, {ibLoad: 0x181c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B41E8
EOPID D_002B41E8 = {0x1049, 0x92, {ibGet: 0x1870}, {ibSet: 0x1870}, {ibLoad: 0x1870}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4210
EOPID D_002B4210 = {0x12, 0x4001, {}, {pfnMethod: func_0010B760}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4238
EOPID D_002B4238 = {6, 0x92, {ibGet: 0x150}, {ibSet: 0x150}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4260
EOPID D_002B4260 = {6, 0x92, {ibGet: 0x154}, {ibSet: 0x154}, {ibLoad: 0x154}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4288
EOPID D_002B4288 = {1, 0x92, {ibGet: 0x15c}, {ibSet: 0x15c}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B42B0
EOPID D_002B42B0 = {0, 0x92, {ibGet: 0x130}, {ibSet: 0x130}, {ibLoad: 0x130}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B42D8
EOPID D_002B42D8 = {0, 0x92, {ibGet: 0x134}, {ibSet: 0x134}, {ibLoad: 0x134}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4300
EOPID D_002B4300 = {0, 0x92, {ibGet: 0x138}, {ibSet: 0x138}, {ibLoad: 0x138}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4328
EOPID D_002B4328 = {1, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4350
EOPID D_002B4350 = {0x12, 0x4001, {}, {pfnMethod: RefWarpStart}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4378
EOPID D_002B4378 = {0x1033, 0x22, {ibGet: 0x13c}, {pmfSet: {0, -1, {Warp_SetState}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B43A0
EOPID D_002B43A0 = {0x12, 0x400, {pfnLoad: func_0010B850}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B43C8
EOPID D_002B43C8 = {0xf, 4, {pmfGet: {0, -1, {GetWarpIrow}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B43F0
EOPID D_002B43F0 = {0x12, 0x400, {pfnLoad: func_0010B8F8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4418
EOPID D_002B4418 = {0x12, 0x400, {pfnLoad: func_0010B970}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4440
EOPID D_002B4440 = {0x12, 0x400, {pfnLoad: RefCallAddBrkTouchClass}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4468
EOPID D_002B4468 = {0x12, 0x400, {pfnLoad: RefCallSpawnAddRsmg}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4490
EOPID D_002B4490 = {0x12, 0x400, {pfnLoad: RefCallSpawnAddTask}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B44B8
EOPID D_002B44B8 = {0x12, 0x400, {pfnLoad: RefAddBrkTouchObject}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B44E0
EOPID D_002B44E0 = {1, 0x92, {ibGet: 0x10c}, {ibSet: 0x10c}, {ibLoad: 0x10c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4508
EOPID D_002B4508 = {0, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4530
EOPID D_002B4530 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4558
EOPID D_002B4558 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4580
EOPID D_002B4580 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B45A8
EOPID D_002B45A8 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B45D0
EOPID D_002B45D0 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B45F8
EOPID D_002B45F8 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4620
EOPID D_002B4620 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4648
EOPID D_002B4648 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberAttachCyl}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4670
EOPID D_002B4670 = {0x1031, 0x92, {ibGet: 0x1bc}, {ibSet: 0x1bc}, {ibLoad: 0x1bc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4698
EOPID D_002B4698 = {0, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B46C0
EOPID D_002B46C0 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B46E8
EOPID D_002B46E8 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4710
EOPID D_002B4710 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4738
EOPID D_002B4738 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4760
EOPID D_002B4760 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4788
EOPID D_002B4788 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B47B0
EOPID D_002B47B0 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B47D8
EOPID D_002B47D8 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberAttachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4800
EOPID D_002B4800 = {0x102c, 0x92, {ibGet: 0x10c}, {ibSet: 0x10c}, {ibLoad: 0x10c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4828
EOPID D_002B4828 = {0, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4850
EOPID D_002B4850 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4878
EOPID D_002B4878 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B48A0
EOPID D_002B48A0 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B48C8
EOPID D_002B48C8 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B48F0
EOPID D_002B48F0 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4918
EOPID D_002B4918 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4940
EOPID D_002B4940 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4968
EOPID D_002B4968 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberAttachFlat}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4990
EOPID D_002B4990 = {1, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B49B8
EOPID D_002B49B8 = {5, 0x92, {ibGet: 0x188}, {ibSet: 0x188}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B49E0
EOPID D_002B49E0 = {0, 0x92, {ibGet: 0x18c}, {ibSet: 0x18c}, {ibLoad: 0x18c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4A08
EOPID D_002B4A08 = {0x2034, 2, {ibGet: 0x190}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4A30
EOPID D_002B4A30 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4A58
EOPID D_002B4A58 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4A80
EOPID D_002B4A80 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4AA8
EOPID D_002B4AA8 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4AD0
EOPID D_002B4AD0 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4AF8
EOPID D_002B4AF8 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4B20
EOPID D_002B4B20 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4B48
EOPID D_002B4B48 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberHbsk}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4B70
EOPID D_002B4B70 = {2, 0x92, {ibGet: 0x1c0}, {ibSet: 0x1c0}, {ibLoad: 0x1c0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4B98
EOPID D_002B4B98 = {0xe, 0x92, {ibGet: 0x1d0}, {ibSet: 0x1d0}, {ibLoad: 0x1d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4BC0
EOPID D_002B4BC0 = {0xe, 0x92, {ibGet: 0x1d4}, {ibSet: 0x1d4}, {ibLoad: 0x1d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4BE8
EOPID D_002B4BE8 = {0, 0x120, {}, {pmfSet: {0, -1, {func_001C3C08}}}, {pmfLoad: {0, -1, {func_001C3C08}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4C10
EOPID D_002B4C10 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4C38
EOPID D_002B4C38 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4C60
EOPID D_002B4C60 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4C88
EOPID D_002B4C88 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4CB0
EOPID D_002B4CB0 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4CD8
EOPID D_002B4CD8 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4D00
EOPID D_002B4D00 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4D28
EOPID D_002B4D28 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberPipe}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4D50
EOPID D_002B4D50 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4D78
EOPID D_002B4D78 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4DA0
EOPID D_002B4DA0 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4DC8
EOPID D_002B4DC8 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4DF0
EOPID D_002B4DF0 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4E18
EOPID D_002B4E18 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4E40
EOPID D_002B4E40 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4E68
EOPID D_002B4E68 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {func_00259C10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4E90
EOPID D_002B4E90 = {0, 0x92, {ibGet: 0x1bc}, {ibSet: 0x1bc}, {ibLoad: 0x1bc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4EB8
EOPID D_002B4EB8 = {1, 0x92, {ibGet: 0x1c0}, {ibSet: 0x1c0}, {ibLoad: 0x1c0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4EE0
EOPID D_002B4EE0 = {1, 0x92, {ibGet: 0x1c4}, {ibSet: 0x1c4}, {ibLoad: 0x1c4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4F08
EOPID D_002B4F08 = {6, 0x92, {ibGet: 0x1c8}, {ibSet: 0x1c8}, {ibLoad: 0x1c8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4F30
EOPID D_002B4F30 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4F58
EOPID D_002B4F58 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4F80
EOPID D_002B4F80 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4FA8
EOPID D_002B4FA8 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4FD0
EOPID D_002B4FD0 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B4FF8
EOPID D_002B4FF8 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5020
EOPID D_002B5020 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5048
EOPID D_002B5048 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberCrv13}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5070
EOPID D_002B5070 = {1, 0x92, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5098
EOPID D_002B5098 = {1, 0x92, {ibGet: 0x108}, {ibSet: 0x108}, {ibLoad: 0x108}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B50C0
EOPID D_002B50C0 = {0, 0x92, {ibGet: 0x10c}, {ibSet: 0x10c}, {ibLoad: 0x10c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B50E8
EOPID D_002B50E8 = {0x200f, 0x92, {ibGet: 0x110}, {ibSet: 0x110}, {ibLoad: 0x110}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5110
EOPID D_002B5110 = {0x201e, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5138
EOPID D_002B5138 = {0x201e, 0x92, {ibGet: 0x174}, {ibSet: 0x174}, {ibLoad: 0x174}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5160
EOPID D_002B5160 = {5, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5188
EOPID D_002B5188 = {0x1011, 0x92, {ibGet: 0x188}, {ibSet: 0x188}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B51B0
EOPID D_002B51B0 = {2, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B51D8
EOPID D_002B51D8 = {0, 0x92, {ibGet: 0x180}, {ibSet: 0x180}, {ibLoad: 0x180}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5200
EOPID D_002B5200 = {0x2030, 0x92, {ibGet: 0x178}, {ibSet: 0x178}, {ibLoad: 0x178}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5228
EOPID D_002B5228 = {0x2030, 0x92, {ibGet: 0x17c}, {ibSet: 0x17c}, {ibLoad: 0x17c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5250
EOPID D_002B5250 = {0, 1, {}, {pfnMethod: RefCallFInvulnerable}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5278; slot 77 through CallPoNAlertLevel
EOPID D_002B5278 = {0x102d, 4, {pmfGet: {0, -1, {(void (*)())CallPoNAlertLevel}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B52A0; slot 79 through CallPoSetPlayable
EOPID D_002B52A0 = {0x1037, 0x24, {pmfGet: {0, -1, {GetPoVjoyMode}}}, {pmfSet: {0, -1, {(void (*)())CallPoSetPlayable}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B52C8
EOPID D_002B52C8 = {0, 4, {pmfGet: {0, -1, {FPoHasVjoyMode}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B52F0
EOPID D_002B52F0 = {0, 4, {pmfGet: {0, -1, {FIsPoSwFocusBase}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5318
EOPID D_002B5318 = {0, 4, {pmfGet: {0, -1, {FIsPoSwFocus}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5340
EOPID D_002B5340 = {0x2089, 2, {ibGet: 0x150}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5368
EOPID D_002B5368 = {0x103c, 0x92, {ibGet: 0x154}, {ibSet: 0x154}, {ibLoad: 0x154}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5390
EOPID D_002B5390 = {0x200f, 0x122, {ibGet: 0x16c}, {pmfSet: {0, -1, {SetPoCameraTn}}}, {pmfLoad: {0, -1, {SetPoCameraTn}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B53B8
EOPID D_002B53B8 = {6, 0x82, {ibGet: 0x204}, {}, {ibLoad: 0x204}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B53E0
EOPID D_002B53E0 = {6, 0x82, {ibGet: 0x20c}, {}, {ibLoad: 0x20c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5408
EOPID D_002B5408 = {6, 0x82, {ibGet: 0x214}, {}, {ibLoad: 0x214}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5430
EOPID D_002B5430 = {0x12, 0x400, {pfnLoad: func_0010BD10}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5458
EOPID D_002B5458 = {6, 0x92, {ibGet: 0x15c}, {ibSet: 0x15c}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5480
EOPID D_002B5480 = {1, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B54A8; slot 76 through CallDprizeSetDprizes
EOPID D_002B54A8 = {0x1034, 0x22, {ibGet: 0x150}, {pmfSet: {0, -1, {(void (*)())CallDprizeSetDprizes}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B54D0
EOPID D_002B54D0 = {0x1034, 0x92, {ibGet: 0x158}, {ibSet: 0x158}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B54F8
EOPID D_002B54F8 = {1, 0x92, {ibGet: 0x21c}, {ibSet: 0x21c}, {ibLoad: 0x21c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5520
EOPID D_002B5520 = {0, 0x92, {ibGet: 0x1c8}, {ibSet: 0x1c8}, {ibLoad: 0x1c8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5548
EOPID D_002B5548 = {0x10, 0x92, {ibGet: 0x224}, {ibSet: 0x224}, {ibLoad: 0x224}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5570
EOPID D_002B5570 = {0xa, 0x92, {ibGet: 0x230}, {ibSet: 0x230}, {ibLoad: 0x230}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5598
EOPID D_002B5598 = {0xa, 0x92, {ibGet: 0x230}, {ibSet: 0x230}, {ibLoad: 0x230}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B55C0
EOPID D_002B55C0 = {5, 0x92, {ibGet: 0x23c}, {ibSet: 0x23c}, {ibLoad: 0x23c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B55E8
EOPID D_002B55E8 = {5, 0x92, {ibGet: 0x240}, {ibSet: 0x240}, {ibLoad: 0x240}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5610
EOPID D_002B5610 = {0x2085, 0x92, {ibGet: 0x230}, {ibSet: 0x230}, {ibLoad: 0x230}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5638
EOPID D_002B5638 = {0x12, 0x400, {pfnLoad: func_0010BDC8}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5660
EOPID D_002B5660 = {0x12, 0x400, {pfnLoad: func_0010BE70}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5688
EOPID D_002B5688 = {0x12, 0x400, {pfnLoad: func_0010BEE8}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B56B0
EOPID D_002B56B0 = {6, 0x24, {pmfGet: {0, -1, {IdCoinLootDef}}}, {pmfSet: {0, -1, {SelectCoinLootDef}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B56D8
EOPID D_002B56D8 = {6, 0x2002, {ibGet: 4}, {}, {}, {0, -1, {func_001C7B10}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5700
EOPID D_002B5700 = {0xa, 0x92, {ibGet: 0x230}, {ibSet: 0x230}, {ibLoad: 0x230}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5728
EOPID D_002B5728 = {0xf, 0x92, {ibGet: 0x3c80}, {ibSet: 0x3c80}, {ibLoad: 0x3c80}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5750
EOPID D_002B5750 = {2, 0xa2, {ibGet: 0x3e10}, {pmfSet: {0, -1, {SetSwFogHsv}}}, {ibLoad: 0x3e10}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5778
EOPID D_002B5778 = {1, 0xa2, {ibGet: 0x3e24}, {pmfSet: {0, -1, {SetSwFogOpacity}}}, {ibLoad: 0x3e24}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B57A0
EOPID D_002B57A0 = {1, 0xa2, {ibGet: 0x3e20}, {pmfSet: {0, -1, {SetSwFogBrightness}}}, {ibLoad: 0x3e20}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B57C8
EOPID D_002B57C8 = {2, 0x2092, {ibGet: 0x3e70}, {ibSet: 0x3e70}, {ibLoad: 0x3e70}, {0, -1, {func_00210978}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B57F0
EOPID D_002B57F0 = {1, 0x2092, {ibGet: 0x3e64}, {ibSet: 0x3e64}, {ibLoad: 0x3e64}, {0, -1, {func_00210978}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5818
EOPID D_002B5818 = {2, 0x2092, {ibGet: 0x3e80}, {ibSet: 0x3e80}, {ibLoad: 0x3e80}, {0, -1, {func_00210978}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5840
EOPID D_002B5840 = {1, 0x2092, {ibGet: 0x3e68}, {ibSet: 0x3e68}, {ibLoad: 0x3e68}, {0, -1, {func_00210978}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5868
EOPID D_002B5868 = {2, 0x2092, {ibGet: 0x3e90}, {ibSet: 0x3e90}, {ibLoad: 0x3e90}, {0, -1, {func_00210978}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5890
EOPID D_002B5890 = {1, 0x2092, {ibGet: 0x3e6c}, {ibSet: 0x3e6c}, {ibLoad: 0x3e6c}, {0, -1, {func_00210978}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B58B8
EOPID D_002B58B8 = {0xd, 0x92, {ibGet: 0x3e00}, {ibSet: 0x3e00}, {ibLoad: 0x3e00}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B58E0
EOPID D_002B58E0 = {0, 0x82, {ibGet: 0x3e38}, {}, {ibLoad: 0x3e38}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5908
EOPID D_002B5908 = {0, 0x92, {ibGet: 0x3e3c}, {ibSet: 0x3e3c}, {ibLoad: 0x3e3c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5930
EOPID D_002B5930 = {0x2032, 4, {pmfGet: {0, -1, {PpoSwFocusBase}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5958
EOPID D_002B5958 = {0x2032, 4, {pmfGet: {0, -1, {PpoSwFocus}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5980
EOPID D_002B5980 = {0x2032, 0x22, {ibGet: 0x3f00}, {pmfSet: {0, -1, {SetSwFocusOverride}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B59A8
EOPID D_002B59A8 = {0x2032, 1, {}, {pfnMethod: func_0010BF70}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B59D0
EOPID D_002B59D0 = {1, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B59F8
EOPID D_002B59F8 = {0xa, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5A20
EOPID D_002B5A20 = {0x2093, 1, {}, {pfnMethod: RefCallSpawnSwHitFx}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5A48
EOPID D_002B5A48 = {0x12, 1, {}, {pfnMethod: func_0010C0A8}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5A70
EOPID D_002B5A70 = {0x12, 0x400, {pfnLoad: func_0010C120}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5A98
EOPID D_002B5A98 = {9, 0x92, {ibGet: 0x45d0}, {ibSet: 0x45d0}, {ibLoad: 0x45d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5AC0
EOPID D_002B5AC0 = {0xa, 0x92, {ibGet: 0x45e0}, {ibSet: 0x45e0}, {ibLoad: 0x45e0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5AE8
EOPID D_002B5AE8 = {6, 0x12, {ibGet: 0x3c88}, {ibSet: 0x3c88}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5B10
EOPID D_002B5B10 = {6, 0x12, {ibGet: 0x3c8c}, {ibSet: 0x3c8c}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5B38
EOPID D_002B5B38 = {0x12, 1, {}, {pfnMethod: RefSetHandsOff}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5B60
EOPID D_002B5B60 = {0x12, 1, {}, {pfnMethod: RefClearHandsOff}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5B88
EOPID D_002B5B88 = {0, 4, {pmfGet: {0, -1, {FSwHandsOff}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5BB0
EOPID D_002B5BB0 = {0x12, 1, {}, {pfnMethod: func_0010C2E8}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5BD8
EOPID D_002B5BD8 = {5, 2, {ibGet: 0x4768}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5C00
EOPID D_002B5C00 = {5, 2, {ibGet: 0x4764}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5C28
EOPID D_002B5C28 = {0x12, 0x400, {pfnLoad: RefAddWrCircleWarp}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5C50
EOPID D_002B5C50 = {0x12, 0x400, {pfnLoad: RefAddWrBendWarp}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5C78
EOPID D_002B5C78 = {2, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5CA0
EOPID D_002B5CA0 = {1, 0x124, {pmfGet: {0, -1, {GetOscillatorWavelength}}}, {pmfSet: {0, -1, {SetOscillatorWavelength}}}, {pmfLoad: {0, -1, {SetOscillatorWavelength}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5CC8
EOPID D_002B5CC8 = {1, 0x2092, {ibGet: 0x68}, {ibSet: 0x68}, {ibLoad: 0x68}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5CF0
EOPID D_002B5CF0 = {1, 0x2092, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5D18
EOPID D_002B5D18 = {2, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5D40
EOPID D_002B5D40 = {2, 0x2092, {ibGet: 0x40}, {ibSet: 0x40}, {ibLoad: 0x40}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5D68
EOPID D_002B5D68 = {0xa, 0x2092, {ibGet: 0x30}, {ibSet: 0x30}, {ibLoad: 0x30}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5D90
EOPID D_002B5D90 = {0xa, 0x2092, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {0, -1, {GetCurrentOscillatorWave}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5DB8
EOPID D_002B5DB8 = {2, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {GetCurrentOscillatorWobble}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5DE0
EOPID D_002B5DE0 = {0xa, 0x2092, {ibGet: 0x30}, {ibSet: 0x30}, {ibLoad: 0x30}, {0, -1, {GetCurrentOscillatorWobble}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5E08
EOPID D_002B5E08 = {1, 0x2092, {ibGet: 0x38}, {ibSet: 0x38}, {ibLoad: 0x38}, {0, -1, {GetCurrentOscillatorWobble}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5E30
EOPID D_002B5E30 = {0x12, 0x400, {pfnLoad: RefAddWrBendNoise}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5E58
EOPID D_002B5E58 = {2, 0x2092, {ibGet: 0x20}, {ibSet: 0x20}, {ibLoad: 0x20}, {0, -1, {GetCurrentOscillatorWobble}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5E80
EOPID D_002B5E80 = {0xa, 0x2092, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {0, -1, {GetCurrentOscillatorWobble}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5EA8
EOPID D_002B5EA8 = {1, 0x2092, {ibGet: 0x88}, {ibSet: 0x88}, {ibLoad: 0x88}, {0, -1, {GetCurrentOscillatorWobble}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5ED0
EOPID D_002B5ED0 = {0x12, 0x400, {pfnLoad: RefCallAddWrSwivelNoise}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5EF8
EOPID D_002B5EF8 = {5, 2, {ibGet: 0x54}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5F20
EOPID D_002B5F20 = {5, 0x12, {ibGet: 0x6e0}, {ibSet: 0x6e0}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5F48
EOPID D_002B5F48 = {0x12, 0x400, {pfnLoad: RefCallSetSlotSoSlot}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5F70
EOPID D_002B5F70 = {0x200a, 0x92, {ibGet: 0x16c}, {ibSet: 0x16c}, {ibLoad: 0x16c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5F98
EOPID D_002B5F98 = {0x200a, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5FC0
EOPID D_002B5FC0 = {0x201e, 0x92, {ibGet: 0x1c8}, {ibSet: 0x1c8}, {ibLoad: 0x1c8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B5FE8
EOPID D_002B5FE8 = {1, 0x92, {ibGet: 0x150}, {ibSet: 0x150}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6010
EOPID D_002B6010 = {1, 0x92, {ibGet: 0x154}, {ibSet: 0x154}, {ibLoad: 0x154}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6038
EOPID D_002B6038 = {0xa, 0x92, {ibGet: 0x158}, {ibSet: 0x158}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6060
EOPID D_002B6060 = {0xa, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6088
EOPID D_002B6088 = {1, 0x92, {ibGet: 0x168}, {ibSet: 0x168}, {ibLoad: 0x168}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B60B0
EOPID D_002B60B0 = {1, 0x122, {ibGet: 0x21c}, {pmfSet: {0, -1, {SetSlotSoSmp}}}, {pmfLoad: {0, -1, {SetSlotSoSmp}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B60D8
EOPID D_002B60D8 = {0x1036, 0x22, {ibGet: 0x220}, {pmfSet: {0, -1, {SetSlotSoState}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6100
EOPID D_002B6100 = {5, 0x92, {ibGet: 0x230}, {ibSet: 0x230}, {ibLoad: 0x230}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6128
EOPID D_002B6128 = {2, 0x92, {ibGet: 0x240}, {ibSet: 0x240}, {ibLoad: 0x240}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6150
EOPID D_002B6150 = {0, 0x92, {ibGet: 0x150}, {ibSet: 0x150}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6178
EOPID D_002B6178 = {0x12, 0x4401, {pfnLoad: RefCallStartFade}, {pfnMethod: RefCallStartFade}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B61A0
EOPID D_002B61A0 = {0xd, 0x92, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B61C8
EOPID D_002B61C8 = {0xd, 0x92, {ibGet: 0x54}, {ibSet: 0x54}, {ibLoad: 0x54}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B61F0
EOPID D_002B61F0 = {0xd, 0x92, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6218
EOPID D_002B6218 = {1, 0x92, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6240
EOPID D_002B6240 = {1, 0x92, {ibGet: 0x64}, {ibSet: 0x64}, {ibLoad: 0x64}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6268
EOPID D_002B6268 = {1, 0x92, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6290
EOPID D_002B6290 = {0x103b, 0x92, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B62B8
EOPID D_002B62B8 = {1, 2, {ibGet: 0x10}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B62E0
EOPID D_002B62E0 = {1, 2, {ibGet: 0x14}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6308
EOPID D_002B6308 = {1, 2, {ibGet: 0x18}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6330
EOPID D_002B6330 = {1, 2, {ibGet: 0x1c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6358
EOPID D_002B6358 = {1, 2, {ibGet: 0x20}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6380
EOPID D_002B6380 = {1, 2, {ibGet: 0x24}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B63A8
EOPID D_002B63A8 = {1, 2, {ibGet: 0x28}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B63D0
EOPID D_002B63D0 = {1, 2, {ibGet: 0x2c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B63F8
EOPID D_002B63F8 = {0, 1, {}, {pfnMethod: RefCallFVjoyButtonPressed}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6420
EOPID D_002B6420 = {0, 1, {}, {pfnMethod: RefCallFVjoyButtonHeld}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6448
EOPID D_002B6448 = {0x2030, 0x92, {ibGet: 0x180}, {ibSet: 0x180}, {ibLoad: 0x180}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6470
EOPID D_002B6470 = {0, 0x92, {ibGet: 0x188}, {ibSet: 0x188}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6498
EOPID D_002B6498 = {0, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B64C0
EOPID D_002B64C0 = {0xa, 0x92, {ibGet: 0x19c}, {ibSet: 0x19c}, {ibLoad: 0x19c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B64E8
EOPID D_002B64E8 = {0xa, 0x92, {ibGet: 0x1a4}, {ibSet: 0x1a4}, {ibLoad: 0x1a4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6510
EOPID D_002B6510 = {0x2006, 0x92, {ibGet: 0x1c0}, {ibSet: 0x1c0}, {ibLoad: 0x1c0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6538
EOPID D_002B6538 = {0x2070, 0x92, {ibGet: 0x1c4}, {ibSet: 0x1c4}, {ibLoad: 0x1c4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6560
EOPID D_002B6560 = {0x2030, 2, {ibGet: 0x1c8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6588
EOPID D_002B6588 = {1, 0x92, {ibGet: 0x18c}, {ibSet: 0x18c}, {ibLoad: 0x18c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B65B0
EOPID D_002B65B0 = {1, 0x92, {ibGet: 0x190}, {ibSet: 0x190}, {ibLoad: 0x190}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B65D8
EOPID D_002B65D8 = {0, 0xa2, {ibGet: 0x1cc}, {pmfSet: {0, -1, {func_00226370}}}, {ibLoad: 0x1cc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6600
EOPID D_002B6600 = {0x2002, 0x92, {ibGet: 0x1d0}, {ibSet: 0x1d0}, {ibLoad: 0x1d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6628
EOPID D_002B6628 = {0, 0x92, {ibGet: 0x1d4}, {ibSet: 0x1d4}, {ibLoad: 0x1d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6650
EOPID D_002B6650 = {0xa, 0x92, {ibGet: 0x1ac}, {ibSet: 0x1ac}, {ibLoad: 0x1ac}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6678
EOPID D_002B6678 = {0x1030, 0x82, {ibGet: 0x124}, {}, {ibLoad: 0x124}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B66A0
EOPID D_002B66A0 = {1, 0x92, {ibGet: 0x128}, {ibSet: 0x128}, {ibLoad: 0x128}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B66C8
EOPID D_002B66C8 = {0xe, 0x92, {ibGet: 0x12c}, {ibSet: 0x12c}, {ibLoad: 0x12c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B66F0
EOPID D_002B66F0 = {0xe, 0x92, {ibGet: 0x130}, {ibSet: 0x130}, {ibLoad: 0x130}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6718
EOPID D_002B6718 = {1, 0x92, {ibGet: 0x134}, {ibSet: 0x134}, {ibLoad: 0x134}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6740
EOPID D_002B6740 = {0x2002, 0x92, {ibGet: 0x138}, {ibSet: 0x138}, {ibLoad: 0x138}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6768
EOPID D_002B6768 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6790
EOPID D_002B6790 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B67B8
EOPID D_002B67B8 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B67E0
EOPID D_002B67E0 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6808
EOPID D_002B6808 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6830
EOPID D_002B6830 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6858
EOPID D_002B6858 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6880
EOPID D_002B6880 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberHnd}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B68A8
EOPID D_002B68A8 = {0x12, 0x400, {pfnLoad: RefCallAddStgSwitchClass}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B68D0
EOPID D_002B68D0 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B68F8
EOPID D_002B68F8 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6920
EOPID D_002B6920 = {0x2002, 2, {ibGet: 0x16c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6948
EOPID D_002B6948 = {0x1011, 2, {ibGet: 0x170}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6970
EOPID D_002B6970 = {0x12, 0x400, {pfnLoad: RefCallAddStgSwitchStage}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6998
EOPID D_002B6998 = {0x12, 0x400, {pfnLoad: RefCallInitStgSwitchPreStage}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B69C0
EOPID D_002B69C0 = {0x12, 0x400, {pfnLoad: RefCallSetStgSwitchStageHits}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B69E8
EOPID D_002B69E8 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {AddStgActionSelectObject}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6A10
EOPID D_002B6A10 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {AddStgActionExplodeObject}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6A38
EOPID D_002B6A38 = {0x12, 0x400, {pfnLoad: RefCallAddStgActionShake}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6A60
EOPID D_002B6A60 = {0x12, 0x400, {pfnLoad: RefCallAddStgActionRumble}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6A88
EOPID D_002B6A88 = {0x12, 0x400, {pfnLoad: RefCallAddStgActionSound}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6AB0
EOPID D_002B6AB0 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {AddStgActionSpliceEvent}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6AD8
EOPID D_002B6AD8 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {AddStgActionShow}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6B00
EOPID D_002B6B00 = {0x12, 0x401, {pfnLoad: RefCallAddStgActionShowGlob}, {pfnMethod: func_0010CC70}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6B28
EOPID D_002B6B28 = {0x12, 0x401, {pfnLoad: RefCallAddStgActionEnablePart}, {pfnMethod: func_0010CD80}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6B50
EOPID D_002B6B50 = {0x12, 0x400, {pfnLoad: RefCallAddStgActionHide}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6B78
EOPID D_002B6B78 = {0x12, 0x401, {pfnLoad: RefCallAddStgActionHideGlob}, {pfnMethod: func_0010CF18}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6BA0
EOPID D_002B6BA0 = {0x12, 0x401, {pfnLoad: RefCallAddStgActionDisablePart}, {pfnMethod: func_0010D028}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6BC8
EOPID D_002B6BC8 = {0x12, 0x400, {pfnLoad: RefCallAddStgActionPostJob}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6BF0
EOPID D_002B6BF0 = {0x104a, 0x12, {ibGet: 0x168}, {ibSet: 0x168}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6C18
EOPID D_002B6C18 = {0x12, 0x4001, {}, {pfnMethod: RefCallSetStgSwitchHitter}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6C40
EOPID D_002B6C40 = {0x12, 1, {}, {pfnMethod: RefCallStepStgSwitch}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6C68
EOPID D_002B6C68 = {0x12, 1, {}, {pfnMethod: RefCallStartMurrayLift}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6C90
EOPID D_002B6C90 = {0x12, 1, {}, {pfnMethod: RefCallStartMurrayThrow}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6CB8
EOPID D_002B6CB8 = {0x12, 1, {}, {pfnMethod: RefCallSetMurrayStateF}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6CE0
EOPID D_002B6CE0 = {0x12, 1, {}, {pfnMethod: RefCallResetMurrayGoalStack}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6D08
EOPID D_002B6D08 = {0x12, 1, {}, {pfnMethod: RefCallStartMurrayFlop}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6D30
EOPID D_002B6D30 = {1, 0x82, {ibGet: 0x130}, {}, {ibLoad: 0x130}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6D58
EOPID D_002B6D58 = {0x2002, 0x92, {ibGet: 0xe0}, {ibSet: 0xe0}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6D80
EOPID D_002B6D80 = {2, 0x92, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6DA8
EOPID D_002B6DA8 = {2, 0x92, {ibGet: 0x100}, {ibSet: 0x100}, {ibLoad: 0x100}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6DD0
EOPID D_002B6DD0 = {2, 0x92, {ibGet: 0x110}, {ibSet: 0x110}, {ibLoad: 0x110}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6DF8
EOPID D_002B6DF8 = {0, 0x92, {ibGet: 0x120}, {ibSet: 0x120}, {ibLoad: 0x120}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6E20
EOPID D_002B6E20 = {1, 0x82, {ibGet: 0x11c}, {}, {ibLoad: 0x11c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6E48
EOPID D_002B6E48 = {1, 0x82, {ibGet: 0x120}, {}, {ibLoad: 0x120}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6E70
EOPID D_002B6E70 = {1, 0x82, {ibGet: 0x124}, {}, {ibLoad: 0x124}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6E98
EOPID D_002B6E98 = {0x2002, 0x92, {ibGet: 0x118}, {ibSet: 0x118}, {ibLoad: 0x118}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6EC0
EOPID D_002B6EC0 = {0x2030, 0x100, {}, {}, {pmfLoad: {0, -1, {func_001BEAA8}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6EE8
EOPID D_002B6EE8 = {0x2004, 0x100, {}, {}, {pmfLoad: {0, -1, {RtAlo_AddLight}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6F10
EOPID D_002B6F10 = {0x12, 0x4001, {}, {pfnMethod: RefCallRtAloShow}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6F38
EOPID D_002B6F38 = {0x12, 0x4001, {}, {pfnMethod: RefCallRtAloHide}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6F60
EOPID D_002B6F60 = {0x2002, 0x92, {ibGet: 0x10c}, {ibSet: 0x10c}, {ibLoad: 0x10c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6F88
EOPID D_002B6F88 = {1, 0x92, {ibGet: 0x110}, {ibSet: 0x110}, {ibLoad: 0x110}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6FB0
EOPID D_002B6FB0 = {0x2072, 0x92, {ibGet: 0x114}, {ibSet: 0x114}, {ibLoad: 0x114}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B6FD8
EOPID D_002B6FD8 = {0x12, 1, {}, {pfnMethod: RefCallVirtual198}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7000
EOPID D_002B7000 = {0, 1, {}, {pfnMethod: RefCallFStateAccepted}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7028
EOPID D_002B7028 = {0x2002, 0x120, {}, {pmfSet: {0, -1, {func_00184028}}}, {pmfLoad: {0, -1, {func_00184028}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7050
EOPID D_002B7050 = {7, 0x120, {}, {pmfSet: {0, -1, {func_00184040}}}, {pmfLoad: {0, -1, {func_00184040}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7078
EOPID D_002B7078 = {0x12, 0x401, {pfnLoad: RefCallAttachPtAddRsmg}, {pfnMethod: RefCallAttachPtAddRsmg}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B70A0
EOPID D_002B70A0 = {0x12, 0x401, {pfnLoad: RefCallAttachPtAddTaskStateRequest}, {pfnMethod: RefCallAttachPtAddTaskStateRequest}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B70C8
EOPID D_002B70C8 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B70F0
EOPID D_002B70F0 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7118
EOPID D_002B7118 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7140
EOPID D_002B7140 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7168
EOPID D_002B7168 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7190
EOPID D_002B7190 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B71B8
EOPID D_002B71B8 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B71E0
EOPID D_002B71E0 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberAttachPt}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7208
EOPID D_002B7208 = {0x2030, 0x92, {ibGet: 0x180}, {ibSet: 0x180}, {ibLoad: 0x180}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7230
EOPID D_002B7230 = {6, 0x80, {}, {}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7258
EOPID D_002B7258 = {6, 0x80, {}, {}, {ibLoad: 0x18c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7280
EOPID D_002B7280 = {6, 0x80, {}, {}, {ibLoad: 0x194}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B72A8
EOPID D_002B72A8 = {6, 0x92, {ibGet: 0x19c}, {ibSet: 0x19c}, {ibLoad: 0x19c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B72D0
EOPID D_002B72D0 = {0x1046, 0x92, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B72F8
EOPID D_002B72F8 = {1, 0x92, {ibGet: 0x54}, {ibSet: 0x54}, {ibLoad: 0x54}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7320
EOPID D_002B7320 = {0xa, 0x92, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7348
EOPID D_002B7348 = {1, 0x92, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7370
EOPID D_002B7370 = {0x1047, 0x92, {ibGet: 0x64}, {ibSet: 0x64}, {ibLoad: 0x64}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7398
EOPID D_002B7398 = {0x2093, 1, {}, {pfnMethod: RefCallPhitfxSpawn}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B73C0
EOPID D_002B73C0 = {0x2075, 2, {ibGet: 0x14}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B73E8
EOPID D_002B73E8 = {2, 0x12, {ibGet: 0x20}, {ibSet: 0x20}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7410
EOPID D_002B7410 = {2, 0x12, {ibGet: 0x30}, {ibSet: 0x30}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7438
EOPID D_002B7438 = {0x1047, 0x12, {ibGet: 0x54}, {ibSet: 0x54}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7460
EOPID D_002B7460 = {0x12, 1, {}, {pfnMethod: RefCallHitFxRemove}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7488
EOPID D_002B7488 = {0, 4, {pmfGet: {0, -1, {FHitFxGone}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B74B0
EOPID D_002B74B0 = {0x206f, 0x92, {ibGet: 0x164}, {ibSet: 0x164}, {ibLoad: 0x164}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B74D8
EOPID D_002B74D8 = {0x2088, 2, {ibGet: 0x168}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7500
EOPID D_002B7500 = {0x1049, 0x92, {ibGet: 0x15c}, {ibSet: 0x15c}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7528
EOPID D_002B7528 = {0, 4, {pmfGet: {0, -1, {FGadgetObjKept}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7550
EOPID D_002B7550 = {0, 4, {pmfGet: {0, -1, {FGadgetObjCanStick}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7578
EOPID D_002B7578 = {0x1011, 0x92, {ibGet: 0x174}, {ibSet: 0x174}, {ibLoad: 0x174}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B75A0
EOPID D_002B75A0 = {5, 0x92, {ibGet: 0x178}, {ibSet: 0x178}, {ibLoad: 0x178}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B75C8
EOPID D_002B75C8 = {0x12, 1, {}, {pfnMethod: RefCallStickGadgetObj}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B75F0
EOPID D_002B75F0 = {0x12, 1, {}, {pfnMethod: RefCallDetonateGadgetObj}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7618
EOPID D_002B7618 = {0x2002, 0x92, {ibGet: 0x16c}, {ibSet: 0x16c}, {ibLoad: 0x16c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7640
EOPID D_002B7640 = {1, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7668
EOPID D_002B7668 = {0x2002, 0x92, {ibGet: 0x1b0}, {ibSet: 0x1b0}, {ibLoad: 0x1b0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7690
EOPID D_002B7690 = {0x2016, 0x92, {ibGet: 0x1010}, {ibSet: 0x1010}, {ibLoad: 0x1010}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B76B8
EOPID D_002B76B8 = {0x2016, 0x92, {ibGet: 0x1014}, {ibSet: 0x1014}, {ibLoad: 0x1014}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B76E0
EOPID D_002B76E0 = {0x2030, 0x92, {ibGet: 0x1050}, {ibSet: 0x1050}, {ibLoad: 0x1050}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7708
EOPID D_002B7708 = {0x12, 1, {}, {pfnMethod: RefCallSetGuardScriptCommand}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7730
EOPID D_002B7730 = {0x206d, 0x92, {ibGet: 0x1064}, {ibSet: 0x1064}, {ibLoad: 0x1064}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7758
EOPID D_002B7758 = {9, 0x92, {ibGet: 0x1070}, {ibSet: 0x1070}, {ibLoad: 0x1070}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7780
EOPID D_002B7780 = {0xa, 0x92, {ibGet: 0x1080}, {ibSet: 0x1080}, {ibLoad: 0x1080}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B77A8
EOPID D_002B77A8 = {1, 0x92, {ibGet: 0x1088}, {ibSet: 0x1088}, {ibLoad: 0x1088}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B77D0
EOPID D_002B77D0 = {0, 0x90, {}, {ibSet: 0x6d}, {ibLoad: 0x6d}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B77F8
EOPID D_002B77F8 = {0x1068, 0x82, {ibGet: 0xa4}, {}, {ibLoad: 0xa4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7820
EOPID D_002B7820 = {0, 0x82, {ibGet: 0xac}, {}, {ibLoad: 0xac}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7848
EOPID D_002B7848 = {1, 0x92, {ibGet: 0x8c}, {ibSet: 0x8c}, {ibLoad: 0x8c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7870
EOPID D_002B7870 = {0x12, 0x4001, {}, {pfnMethod: func_0010DAF0}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7898
EOPID D_002B7898 = {0x12, 0x4001, {}, {pfnMethod: func_0010DB78}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B78C0
EOPID D_002B78C0 = {0x12, 1, {}, {pfnMethod: RefCallStartBlotLabel}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B78E8
EOPID D_002B78E8 = {0x12, 1, {}, {pfnMethod: RefCallRewindBlotLabel}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7910
EOPID D_002B7910 = {0x12, 1, {}, {pfnMethod: RefCallSeekBlotLabel}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7938
EOPID D_002B7938 = {0x12, 1, {}, {pfnMethod: RefCallSeekBlotLabelTime}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7960
EOPID D_002B7960 = {0x12, 1, {}, {pfnMethod: RefCallSetBlotLabelListFromRef}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7988
EOPID D_002B7988 = {0x10, 0x92, {ibGet: 0xcc}, {ibSet: 0xcc}, {ibLoad: 0xcc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B79B0
EOPID D_002B79B0 = {0x10, 0x92, {ibGet: 0xd0}, {ibSet: 0xd0}, {ibLoad: 0xd0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B79D8
EOPID D_002B79D8 = {0x10, 0x92, {ibGet: 0xd4}, {ibSet: 0xd4}, {ibLoad: 0xd4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7A00
EOPID D_002B7A00 = {0x10, 0x92, {ibGet: 0xd8}, {ibSet: 0xd8}, {ibLoad: 0xd8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7A28
EOPID D_002B7A28 = {0x10, 0x92, {ibGet: 0xdc}, {ibSet: 0xdc}, {ibLoad: 0xdc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7A50
EOPID D_002B7A50 = {0x10, 0x92, {ibGet: 0xe0}, {ibSet: 0xe0}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7A78
EOPID D_002B7A78 = {0x10, 0x92, {ibGet: 0xe4}, {ibSet: 0xe4}, {ibLoad: 0xe4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7AA0
EOPID D_002B7AA0 = {0x10, 0x92, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7AC8
EOPID D_002B7AC8 = {0x10, 0x92, {ibGet: 0xec}, {ibSet: 0xec}, {ibLoad: 0xec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7AF0
EOPID D_002B7AF0 = {0x10, 0x92, {ibGet: 0xf0}, {ibSet: 0xf0}, {ibLoad: 0xf0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7B18
EOPID D_002B7B18 = {0x10, 0x92, {ibGet: 0x110}, {ibSet: 0x110}, {ibLoad: 0x110}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7B40
EOPID D_002B7B40 = {0x10, 0x92, {ibGet: 0x114}, {ibSet: 0x114}, {ibLoad: 0x114}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7B68
EOPID D_002B7B68 = {0x10, 0x92, {ibGet: 0x118}, {ibSet: 0x118}, {ibLoad: 0x118}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7B90
EOPID D_002B7B90 = {0x10, 0x92, {ibGet: 0x11c}, {ibSet: 0x11c}, {ibLoad: 0x11c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7BB8
EOPID D_002B7BB8 = {0x10, 0x92, {ibGet: 0x120}, {ibSet: 0x120}, {ibLoad: 0x120}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7BE0
EOPID D_002B7BE0 = {0, 2, {ibGet: 0x110}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7C08
EOPID D_002B7C08 = {0, 0x92, {ibGet: 0x114}, {ibSet: 0x114}, {ibLoad: 0x114}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7C30
EOPID D_002B7C30 = {0x12, 0x400, {pfnLoad: RefCallJobBlotAddOptionalJob}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7C58
EOPID D_002B7C58 = {0x12, 0x400, {pfnLoad: RefCallJobBlotAddRequiredJob}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7C80
EOPID D_002B7C80 = {0x12, 0x400, {pfnLoad: RefCallAddLootDef}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7CA8
EOPID D_002B7CA8 = {0x12, 0x400, {pfnLoad: RefCallClearLootDef}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7CD0
EOPID D_002B7CD0 = {0x12, 0x400, {pfnLoad: RefCallAddLootDefGlob}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7CF8
EOPID D_002B7CF8 = {6, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {func_0013C4D8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7D20
EOPID D_002B7D20 = {0x201e, 0x92, {ibGet: 0x164}, {ibSet: 0x164}, {ibLoad: 0x164}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7D48
EOPID D_002B7D48 = {2, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7D70
EOPID D_002B7D70 = {6, 0x24, {pmfGet: {0, -1, {LootId}}}, {pmfSet: {0, -1, {SelectLootDef}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7D98
EOPID D_002B7D98 = {6, 0x2002, {ibGet: 0x14}, {}, {}, {0, -1, {func_0013C4D8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7DC0
EOPID D_002B7DC0 = {6, 0x2002, {ibGet: 4}, {}, {}, {0, -1, {func_0013C4D8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7DE8
EOPID D_002B7DE8 = {0, 0x2080, {}, {}, {ibLoad: 0xc}, {0, -1, {func_0013C4D8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7E10
EOPID D_002B7E10 = {0, 0x2080, {}, {}, {ibLoad: 8}, {0, -1, {func_0013C4D8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7E38
EOPID D_002B7E38 = {0, 0x2080, {}, {}, {ibLoad: 0x10}, {0, -1, {func_0013C4D8}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7E60
EOPID D_002B7E60 = {0x1042, 2, {ibGet: 0x184}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7E88
EOPID D_002B7E88 = {0x2025, 2, {ibGet: 0x15c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7EB0
EOPID D_002B7EB0 = {0x2034, 2, {ibGet: 0x160}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7ED8
EOPID D_002B7ED8 = {6, 0x82, {ibGet: 0x184}, {}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7F00
EOPID D_002B7F00 = {0x12, 1, {}, {pfnMethod: RefCallCrfodbSetLootId}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7F28
EOPID D_002B7F28 = {0, 0x92, {ibGet: 0x190}, {ibSet: 0x190}, {ibLoad: 0x190}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7F50
EOPID D_002B7F50 = {0x2067, 2, {ibGet: 0x194}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7F78
EOPID D_002B7F78 = {6, 0x92, {ibGet: 0x188}, {ibSet: 0x188}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7FA0
EOPID D_002B7FA0 = {6, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7FC8
EOPID D_002B7FC8 = {1, 0x92, {ibGet: 0x18c}, {ibSet: 0x18c}, {ibLoad: 0x18c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B7FF0
EOPID D_002B7FF0 = {0, 1, {}, {pfnMethod: RefCallFCanLease}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8018
EOPID D_002B8018 = {0x2002, 1, {}, {pfnMethod: RefCallPloLeaseCloneObject}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8040
EOPID D_002B8040 = {0x2002, 4, {pmfGet: {0, -1, {PloLeased}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8068
EOPID D_002B8068 = {0x2002, 1, {}, {pfnMethod: RefCallEnsureLeasedObject}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8090
EOPID D_002B8090 = {0, 0x92, {ibGet: 0xe4}, {ibSet: 0xe4}, {ibLoad: 0xe4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B80B8
EOPID D_002B80B8 = {0x12, 1, {}, {pfnMethod: RefCallLockLeaseOfPlo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B80E0
EOPID D_002B80E0 = {0x12, 1, {}, {pfnMethod: RefCallUnlockLeaseOfPlo}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8108
EOPID D_002B8108 = {0xa002, 4, {pmfGet: {0, -1, {RefClonePoolLeasedObjects}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8130
EOPID D_002B8130 = {0x2003, 0x92, {ibGet: 0x15c}, {ibSet: 0x15c}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8158
EOPID D_002B8158 = {0x200f, 0x2092, {}, {}, {}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8180
EOPID D_002B8180 = {0, 0x2092, {ibGet: 4}, {ibSet: 4}, {ibLoad: 4}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B81A8
EOPID D_002B81A8 = {1, 0x2092, {ibGet: 8}, {ibSet: 8}, {ibLoad: 8}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B81D0
EOPID D_002B81D0 = {0, 0x2092, {ibGet: 0xc}, {ibSet: 0xc}, {ibLoad: 0xc}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B81F8
EOPID D_002B81F8 = {0x106a, 0x2092, {ibGet: 0x10}, {ibSet: 0x10}, {ibLoad: 0x10}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8220
EOPID D_002B8220 = {0x10, 0x2092, {ibGet: 0x14}, {ibSet: 0x14}, {ibLoad: 0x14}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8248
EOPID D_002B8248 = {0x2002, 0x2080, {}, {}, {ibLoad: 0x18}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8270
EOPID D_002B8270 = {0x106c, 0x2092, {ibGet: 0x1c}, {ibSet: 0x1c}, {ibLoad: 0x1c}, {0, -1, {PmemberAttachZone}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8298
EOPID D_002B8298 = {1, 0x82, {ibGet: 0x50}, {}, {ibLoad: 0x50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B82C0
EOPID D_002B82C0 = {1, 0x82, {ibGet: 0x54}, {}, {ibLoad: 0x54}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B82E8
EOPID D_002B82E8 = {1, 0x82, {ibGet: 0x58}, {}, {ibLoad: 0x58}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8310
EOPID D_002B8310 = {1, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8338
EOPID D_002B8338 = {1, 0x92, {ibGet: 0xe0}, {ibSet: 0xe0}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8360
EOPID D_002B8360 = {1, 0x92, {ibGet: 0xe4}, {ibSet: 0xe4}, {ibLoad: 0xe4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8388
EOPID D_002B8388 = {1, 0x92, {ibGet: 0xe8}, {ibSet: 0xe8}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B83B0
EOPID D_002B83B0 = {0x10, 0x92, {ibGet: 0xf4}, {ibSet: 0xf4}, {ibLoad: 0xf4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B83D8
EOPID D_002B83D8 = {0x10, 0x92, {ibGet: 0xf8}, {ibSet: 0xf8}, {ibLoad: 0xf8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8400
EOPID D_002B8400 = {0x10, 0x92, {ibGet: 0xfc}, {ibSet: 0xfc}, {ibLoad: 0xfc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8428
EOPID D_002B8428 = {0x2085, 0x92, {ibGet: 0xec}, {ibSet: 0xec}, {ibLoad: 0xec}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8450
EOPID D_002B8450 = {0x206b, 0x92, {ibGet: 0x100}, {ibSet: 0x100}, {ibLoad: 0x100}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8478
EOPID D_002B8478 = {1, 0x92, {ibGet: 0x104}, {ibSet: 0x104}, {ibLoad: 0x104}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B84A0
EOPID D_002B84A0 = {0, 4, {pmfGet: {0, -1, {FReconTargetDone}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B84C8
EOPID D_002B84C8 = {0, 0x92, {ibGet: 0x10c}, {ibSet: 0x10c}, {ibLoad: 0x10c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B84F0
EOPID D_002B84F0 = {0x10, 0x92, {ibGet: 0x110}, {ibSet: 0x110}, {ibLoad: 0x110}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8518
EOPID D_002B8518 = {0x12, 1, {}, {pfnMethod: RefCallStartWipe}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8540
EOPID D_002B8540 = {0x2002, 0x120, {}, {pmfSet: {0, -1, {SetCrvRopeStart}}}, {pmfLoad: {0, -1, {SetCrvRopeStart}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8568
EOPID D_002B8568 = {0x2002, 0x120, {}, {pmfSet: {0, -1, {SetCrvRopeEnd}}}, {pmfLoad: {0, -1, {SetCrvRopeEnd}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8590
EOPID D_002B8590 = {1, 0x124, {pmfGet: {0, -1, {SEndCrvAttachment}}}, {pmfSet: {0, -1, {SetCrvRopeLength}}}, {pmfLoad: {0, -1, {SetCrvRopeLength}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B85B8
EOPID D_002B85B8 = {2, 0x2092, {}, {}, {}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B85E0
EOPID D_002B85E0 = {0x104b, 0x124, {pmfGet: {0, -1, {GetCrvRopeMode}}}, {pmfSet: {0, -1, {SetCrvRopeMode}}}, {pmfLoad: {0, -1, {SetCrvRopeMode}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8608
EOPID D_002B8608 = {1, 0x2092, {ibGet: 0x64}, {ibSet: 0x64}, {ibLoad: 0x64}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8630
EOPID D_002B8630 = {1, 0x2092, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8658
EOPID D_002B8658 = {1, 0x2092, {ibGet: 0x74}, {ibSet: 0x74}, {ibLoad: 0x74}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8680
EOPID D_002B8680 = {1, 0x2092, {ibGet: 0x7c}, {ibSet: 0x7c}, {ibLoad: 0x7c}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B86A8
EOPID D_002B86A8 = {1, 0x2092, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B86D0
EOPID D_002B86D0 = {1, 0x2092, {ibGet: 0x68}, {ibSet: 0x68}, {ibLoad: 0x68}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B86F8
EOPID D_002B86F8 = {1, 0x2092, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8720
EOPID D_002B8720 = {1, 0x2092, {ibGet: 0x78}, {ibSet: 0x78}, {ibLoad: 0x78}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8748
EOPID D_002B8748 = {1, 0x2092, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8770
EOPID D_002B8770 = {1, 0x2092, {ibGet: 0x88}, {ibSet: 0x88}, {ibLoad: 0x88}, {0, -1, {PattachCrv}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8798
EOPID D_002B8798 = {2, 1, {}, {pfnMethod: RefCallPosClosestOnCrv}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B87C0
EOPID D_002B87C0 = {1, 0x24, {pmfGet: {0, -1, {GetXfRefLimitLo}}}, {pmfSet: {0, -1, {SetXfRefLimitLo}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B87E8
EOPID D_002B87E8 = {1, 0x24, {pmfGet: {0, -1, {GetXfRefLimitHi}}}, {pmfSet: {0, -1, {SetXfRefLimitHi}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8810
EOPID D_002B8810 = {1, 0x24, {pmfGet: {0, -1, {func_001F8870}}}, {pmfSet: {0, -1, {func_001F8898}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8838
EOPID D_002B8838 = {1, 0x2012, {ibGet: 0xa8}, {ibSet: 0xa8}, {}, {0, -1, {XfRef_Wake}}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8860
EOPID D_002B8860 = {0x12, 1, {}, {pfnMethod: RefCallXfRefSetGoalPointWorld}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8888
EOPID D_002B8888 = {0x12, 1, {}, {pfnMethod: RefCallXfRefSetGoalEulerWorld}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B88B0
EOPID D_002B88B0 = {0x12, 1, {}, {pfnMethod: RefCallXfRefSetGoalRange}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B88D8
EOPID D_002B88D8 = {0x12, 1, {}, {pfnMethod: RefCallXfRefSetKind16Params}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8900
EOPID D_002B8900 = {0x1011, 0x24, {pmfGet: {0, -1, {func_00256350}}}, {pmfSet: {0, -1, {func_00256328}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8928
EOPID D_002B8928 = {5, 0x24, {pmfGet: {0, -1, {func_00256318}}}, {pmfSet: {0, -1, {func_002562F0}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8950
EOPID D_002B8950 = {1, 0x24, {pmfGet: {0, -1, {func_002562E0}}}, {pmfSet: {0, -1, {func_002562B8}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8978
EOPID D_002B8978 = {0, 0x100, {}, {}, {pmfLoad: {0, -1, {func_001628B0}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B89A0
EOPID D_002B89A0 = {0x12, 0x400, {pfnLoad: RefCallAddJobFailEvent}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B89C8
EOPID D_002B89C8 = {0x12, 0x400, {pfnLoad: RefCallAddJobCompleteEvent}, {}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B89F0
EOPID D_002B89F0 = {0x12, 1, {}, {pfnMethod: RefCallFailJob}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8A18
EOPID D_002B8A18 = {0x12, 1, {}, {pfnMethod: RefCallRestartJob}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8A40
EOPID D_002B8A40 = {0x12, 1, {}, {pfnMethod: RefCallCompleteJob}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8A68
EOPID D_002B8A68 = {0, 0x92, {ibGet: 0x74}, {ibSet: 0x74}, {ibLoad: 0x74}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8A90
EOPID D_002B8A90 = {0, 0x92, {ibGet: 0x78}, {ibSet: 0x78}, {ibLoad: 0x78}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8AB8
EOPID D_002B8AB8 = {0x2085, 0x92, {ibGet: 0x64}, {ibSet: 0x64}, {ibLoad: 0x64}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8AE0
EOPID D_002B8AE0 = {0x2085, 0x92, {ibGet: 0x68}, {ibSet: 0x68}, {ibLoad: 0x68}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8B08
EOPID D_002B8B08 = {0x10, 0x92, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8B30
EOPID D_002B8B30 = {0x10, 0x92, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8B58
EOPID D_002B8B58 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8B80
EOPID D_002B8B80 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8BA8
EOPID D_002B8BA8 = {5, 2, {ibGet: 0x7c}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8BD0
EOPID D_002B8BD0 = {0x12, 1, {}, {pfnMethod: RefCallResetJob}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8BF8
EOPID D_002B8BF8 = {0, 4, {pmfGet: {0, -1, {FEndTaskComplete}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8C20
EOPID D_002B8C20 = {0, 4, {pmfGet: {0, -1, {FIsCurrentJob}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8C48
EOPID D_002B8C48 = {0x1051, 2, {ibGet: 0xf0}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8C70
EOPID D_002B8C70 = {0x2002, 2, {ibGet: 0xf4}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8C98
EOPID D_002B8C98 = {0x12, 0x400, {pfnLoad: RefCallAddJobToggle}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8CC0
EOPID D_002B8CC0 = {0x12, 0x400, {pfnLoad: RefCallAddJobAnim}, {}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8CE8
EOPID D_002B8CE8 = {0xa, 0x80, {}, {}, {ibLoad: 0x9c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8D10
EOPID D_002B8D10 = {0x12, 0x400, {pfnLoad: RefCallSetJobCompleteAseg}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8D38
EOPID D_002B8D38 = {0x201a, 0x8092, {ibGet: 0xcc}, {ibSet: 0xcc}, {ibLoad: 0xcc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8D60
EOPID D_002B8D60 = {0x16, 0x80, {}, {}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8D88
EOPID D_002B8D88 = {0x16, 0x80, {}, {}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8DB0
EOPID D_002B8DB0 = {0x16, 0x80, {}, {}, {ibLoad: 0xd0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8DD8
EOPID D_002B8DD8 = {0x16, 0x80, {}, {}, {ibLoad: 0xd8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8E00
EOPID D_002B8E00 = {0x2084, 0x92, {ibGet: 0x7c}, {ibSet: 0x7c}, {ibLoad: 0x7c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8E28
EOPID D_002B8E28 = {0x10, 0x92, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8E50
EOPID D_002B8E50 = {0, 0x92, {ibGet: 0x60}, {ibSet: 0x60}, {ibLoad: 0x60}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8E78
EOPID D_002B8E78 = {5, 2, {ibGet: 0x64}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8EA0
EOPID D_002B8EA0 = {0, 4, {pmfGet: {0, -1, {FTaskComplete}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8EC8
EOPID D_002B8EC8 = {0, 4, {pmfGet: {0, -1, {FIsCurrentTask}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8EF0
EOPID D_002B8EF0 = {6, 4, {pmfGet: {0, -1, {func_00164098}}}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8F18
EOPID D_002B8F18 = {0, 0x92, {ibGet: 0x6c}, {ibSet: 0x6c}, {ibLoad: 0x6c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8F40
EOPID D_002B8F40 = {0, 0x92, {ibGet: 0x70}, {ibSet: 0x70}, {ibLoad: 0x70}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8F68
EOPID D_002B8F68 = {0, 0x92, {ibGet: 0x74}, {ibSet: 0x74}, {ibLoad: 0x74}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8F90
EOPID D_002B8F90 = {6, 0x92, {ibGet: 0xb8}, {ibSet: 0xb8}, {ibLoad: 0xb8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8FB8
EOPID D_002B8FB8 = {0xf, 0x92, {ibGet: 0xbc}, {ibSet: 0xbc}, {ibLoad: 0xbc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B8FE0
EOPID D_002B8FE0 = {6, 0x92, {ibGet: 0xc0}, {ibSet: 0xc0}, {ibLoad: 0xc0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9008
EOPID D_002B9008 = {0, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9030
EOPID D_002B9030 = {0x201a, 0x8092, {ibGet: 0xc4}, {ibSet: 0xc4}, {ibLoad: 0xc4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9058
EOPID D_002B9058 = {0x206b, 0x8092, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9080
EOPID D_002B9080 = {0x12, 1, {}, {pfnMethod: RefCallRequestTaskState}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B90A8
EOPID D_002B90A8 = {0x12, 1, {}, {pfnMethod: RefCallForceTaskState}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B90D0
EOPID D_002B90D0 = {0x1051, 2, {ibGet: 0xf4}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B90F8
EOPID D_002B90F8 = {0x2002, 2, {ibGet: 0xf8}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9120
EOPID D_002B9120 = {0x12, 1, {}, {pfnMethod: RefCallSendTaskTimeLimit}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9148
EOPID D_002B9148 = {1, 0x92, {ibGet: 0x78}, {ibSet: 0x78}, {ibLoad: 0x78}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9170
EOPID D_002B9170 = {0x104f, 2, {ibGet: 0x54}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9198
EOPID D_002B9198 = {0x12, 0x400, {pfnLoad: RefCallAddTaskToggle}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B91C0
EOPID D_002B91C0 = {0x12, 0x400, {pfnLoad: RefCallAddTaskAnim}, {}, {cArg: 6}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B91E8
EOPID D_002B91E8 = {0, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9210
EOPID D_002B9210 = {0x12, 1, {}, {pfnMethod: RefCallForceTaskLocked}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9238
EOPID D_002B9238 = {0x12, 0x4001, {}, {pfnMethod: RefCallForceTaskActive}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9260
EOPID D_002B9260 = {0x12, 0x4001, {}, {pfnMethod: RefForceTaskComplete}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9288
EOPID D_002B9288 = {0x12, 1, {}, {pfnMethod: RefForceTaskClosed}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B92B0
EOPID D_002B92B0 = {0x12, 1, {}, {pfnMethod: RefSwitchCurrentTask}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B92D8
EOPID D_002B92D8 = {0x16, 0x80, {}, {}, {ibLoad: 0xc8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9300
EOPID D_002B9300 = {0x16, 0x80, {}, {}, {ibLoad: 0xd0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9328
EOPID D_002B9328 = {0x16, 0x80, {}, {}, {ibLoad: 0xd8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9350
EOPID D_002B9350 = {0x16, 0x80, {}, {}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9378
EOPID D_002B9378 = {0x16, 0x80, {}, {}, {ibLoad: 0xe8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B93A0
EOPID D_002B93A0 = {0x12, 1, {}, {pfnMethod: RefShowHudLabel}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B93C8
EOPID D_002B93C8 = {0x12, 1, {}, {pfnMethod: RefClearHudLabel}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B93F0
EOPID D_002B93F0 = {0x10, 2, {ibGet: 0x18}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9418
EOPID D_002B9418 = {0x10, 2, {ibGet: 0x20}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9440
EOPID D_002B9440 = {1, 0x82, {ibGet: 0x150}, {}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9468
EOPID D_002B9468 = {5, 0x82, {ibGet: 0x158}, {}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9490
EOPID D_002B9490 = {0, 0x82, {ibGet: 0x154}, {}, {ibLoad: 0x154}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B94B8
EOPID D_002B94B8 = {2, 0x92, {ibGet: 0x170}, {ibSet: 0x170}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B94E0
EOPID D_002B94E0 = {1, 0x92, {ibGet: 0x168}, {ibSet: 0x168}, {ibLoad: 0x168}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9508
EOPID D_002B9508 = {0x2003, 0x92, {ibGet: 0x180}, {ibSet: 0x180}, {ibLoad: 0x180}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9530
EOPID D_002B9530 = {1, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9558
EOPID D_002B9558 = {0x200a, 0x82, {ibGet: 0x150}, {}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9580
EOPID D_002B9580 = {6, 0x82, {ibGet: 0x110}, {}, {ibLoad: 0x110}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B95A8
EOPID D_002B95A8 = {7, 0x92, {ibGet: 0x154}, {ibSet: 0x154}, {ibLoad: 0x154}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B95D0
EOPID D_002B95D0 = {0xa, 0x92, {ibGet: 0x158}, {ibSet: 0x158}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B95F8
EOPID D_002B95F8 = {0x2085, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9620
EOPID D_002B9620 = {0x1055, 0x92, {ibGet: 0x150}, {ibSet: 0x150}, {ibLoad: 0x150}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9648
EOPID D_002B9648 = {0x2003, 0x82, {ibGet: 0x168}, {}, {ibLoad: 0x168}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9670
EOPID D_002B9670 = {0x2030, 0x82, {ibGet: 0x16c}, {}, {ibLoad: 0x16c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9698
EOPID D_002B9698 = {0x2030, 0x82, {ibGet: 0x170}, {}, {ibLoad: 0x170}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B96C0
EOPID D_002B96C0 = {0x2030, 0x82, {ibGet: 0x174}, {}, {ibLoad: 0x174}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B96E8
EOPID D_002B96E8 = {0x12, 0, {}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9710
EOPID D_002B9710 = {0x2084, 0x82, {ibGet: 0x188}, {}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9738
EOPID D_002B9738 = {0x1049, 0x82, {ibGet: 0x184}, {}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9760
EOPID D_002B9760 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {func_001732E0}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9788
EOPID D_002B9788 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {func_00173318}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B97B0
EOPID D_002B97B0 = {6, 0x100, {}, {}, {pmfLoad: {0, -1, {func_00173358}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B97D8
EOPID D_002B97D8 = {5, 0x92, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9800
EOPID D_002B9800 = {0x2006, 0x100, {}, {}, {pmfLoad: {0, -1, {func_00173398}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9828
EOPID D_002B9828 = {0, 0x92, {ibGet: 0x84}, {ibSet: 0x84}, {ibLoad: 0x84}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9850
EOPID D_002B9850 = {0, 0x92, {ibGet: 0x88}, {ibSet: 0x88}, {ibLoad: 0x88}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9878
EOPID D_002B9878 = {0, 0x92, {ibGet: 0x8c}, {ibSet: 0x8c}, {ibLoad: 0x8c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B98A0
EOPID D_002B98A0 = {1, 0x92, {ibGet: 0x80}, {ibSet: 0x80}, {ibLoad: 0x80}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B98C8
EOPID D_002B98C8 = {2, 0x100, {}, {}, {pmfLoad: {0, -1, {AddSpawnerOffset}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B98F0
EOPID D_002B98F0 = {1, 0x92, {ibGet: 0xa0}, {ibSet: 0xa0}, {ibLoad: 0xa0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9918
EOPID D_002B9918 = {1, 0x92, {ibGet: 0xa4}, {ibSet: 0xa4}, {ibLoad: 0xa4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9940
EOPID D_002B9940 = {0x1067, 0x92, {ibGet: 0xac}, {ibSet: 0xac}, {ibLoad: 0xac}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9968
EOPID D_002B9968 = {0x206f, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9990
EOPID D_002B9990 = {0x12, 0x400, {pfnLoad: RefAddHubEntry}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B99B8
EOPID D_002B99B8 = {0x12, 0x401, {pfnLoad: RefSetHubAllowedStates}, {pfnMethod: RefSetHubAllowedStates}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B99E0
EOPID D_002B99E0 = {0x12, 0x400, {pfnLoad: RefAddGuardPost}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9A08
EOPID D_002B9A08 = {2, 1, {}, {pfnMethod: RefPosAimAtPlayer}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9A30
EOPID D_002B9A30 = {0x206d, 0x92, {ibGet: 0x2c0}, {ibSet: 0x2c0}, {ibLoad: 0x2c0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9A58
EOPID D_002B9A58 = {0x12, 0x400, {pfnLoad: RefAddDancerMove}, {}, {cArg: 5}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9A80
EOPID D_002B9A80 = {1, 0x92, {ibGet: 0x58}, {ibSet: 0x58}, {ibLoad: 0x58}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9AA8
EOPID D_002B9AA8 = {1, 0x92, {ibGet: 0x5c}, {ibSet: 0x5c}, {ibLoad: 0x5c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9AD0
EOPID D_002B9AD0 = {0x12, 0x400, {pfnLoad: RefAddRhythmCrowd}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9AF8
EOPID D_002B9AF8 = {0xa, 0x82, {ibGet: 0x234}, {}, {ibLoad: 0x234}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9B20
EOPID D_002B9B20 = {5, 0x92, {ibGet: 0x280}, {ibSet: 0x280}, {ibLoad: 0x280}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9B48
EOPID D_002B9B48 = {0xb, 0x92, {ibGet: 0x28c}, {ibSet: 0x28c}, {ibLoad: 0x28c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9B70
EOPID D_002B9B70 = {1, 0x92, {ibGet: 0x298}, {ibSet: 0x298}, {ibLoad: 0x298}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9B98
EOPID D_002B9B98 = {1, 0x92, {ibGet: 0x29c}, {ibSet: 0x29c}, {ibLoad: 0x29c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9BC0
EOPID D_002B9BC0 = {1, 0x92, {ibGet: 0x2a0}, {ibSet: 0x2a0}, {ibLoad: 0x2a0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9BE8
EOPID D_002B9BE8 = {1, 0x92, {ibGet: 0x2a4}, {ibSet: 0x2a4}, {ibLoad: 0x2a4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9C10
EOPID D_002B9C10 = {0x1059, 0x122, {ibGet: 0x50}, {pmfSet: {0, -1, {SetRhythmState}}}, {pmfLoad: {0, -1, {SetRhythmState}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9C38
EOPID D_002B9C38 = {1, 2, {ibGet: 0x284}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9C60
EOPID D_002B9C60 = {0x12, 1, {}, {pfnMethod: RefResetRhythmScore}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9C88
EOPID D_002B9C88 = {0x2033, 2, {ibGet: 0x10}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9CB0
EOPID D_002B9CB0 = {0x2071, 2, {ibGet: 0x30}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9CD8
EOPID D_002B9CD8 = {0x12, 1, {}, {pfnMethod: RefJumpGuardScript}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9D00
EOPID D_002B9D00 = {0x12, 1, {}, {pfnMethod: RefSendGuardNoticeMessage}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9D28
EOPID D_002B9D28 = {0x105a, 0x92, {ibGet: 0x50}, {ibSet: 0x50}, {ibLoad: 0x50}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9D50
EOPID D_002B9D50 = {0x12, 0x400, {pfnLoad: RefAddWaypointNode}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9D78
EOPID D_002B9D78 = {5, 0x92, {ibGet: 0x180}, {ibSet: 0x180}, {ibLoad: 0x180}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9DA0
EOPID D_002B9DA0 = {5, 0x92, {ibGet: 0x184}, {ibSet: 0x184}, {ibLoad: 0x184}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9DC8
EOPID D_002B9DC8 = {5, 0x92, {ibGet: 0x188}, {ibSet: 0x188}, {ibLoad: 0x188}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9DF0
EOPID D_002B9DF0 = {0x201e, 0x92, {ibGet: 0x190}, {ibSet: 0x190}, {ibLoad: 0x190}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9E18
EOPID D_002B9E18 = {0x12, 1, {}, {pfnMethod: RefCallSlot290}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9E40
EOPID D_002B9E40 = {0x12, 1, {}, {pfnMethod: RefCallSlot298}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9E68
EOPID D_002B9E68 = {9, 0x92, {ibGet: 0x1a0}, {ibSet: 0x1a0}, {ibLoad: 0x1a0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9E90
EOPID D_002B9E90 = {0xa, 0x92, {ibGet: 0x1b0}, {ibSet: 0x1b0}, {ibLoad: 0x1b0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9EB8
EOPID D_002B9EB8 = {0x12, 0x400, {pfnLoad: RefUseStepguardDeathAnimation}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9EE0
EOPID D_002B9EE0 = {0x12, 0x400, {pfnLoad: RefCall1800D8}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9F08
EOPID D_002B9F08 = {0x207e, 0x92, {ibGet: 0x2a0}, {ibSet: 0x2a0}, {ibLoad: 0x2a0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9F30
EOPID D_002B9F30 = {0xe, 0x92, {ibGet: 0x2a8}, {ibSet: 0x2a8}, {ibLoad: 0x2a8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9F58
EOPID D_002B9F58 = {0x12, 0x400, {pfnLoad: RefChaser_SetStateAnim}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9F80
EOPID D_002B9F80 = {1, 0x100, {}, {}, {pmfLoad: {0, -1, {Chaser_SetTurnSmp}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9FA8
EOPID D_002B9FA8 = {1, 0x100, {}, {}, {pmfLoad: {0, -1, {Chaser_SetSpeedGain}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9FD0
EOPID D_002B9FD0 = {0x2011, 0x92, {ibGet: 0x1d0}, {ibSet: 0x1d0}, {ibLoad: 0x1d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2B9FF8
EOPID D_002B9FF8 = {0x2002, 0x92, {ibGet: 0x1d4}, {ibSet: 0x1d4}, {ibLoad: 0x1d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA020
EOPID D_002BA020 = {0x12, 0x401, {pfnLoad: RefChaser_SetStateDistanceRanges}, {pfnMethod: RefChaser_SetStateDistanceRanges}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA048
EOPID D_002BA048 = {0x12, 0x401, {pfnLoad: RefChaser_SetStateAngleRanges}, {pfnMethod: RefChaser_SetStateAngleRanges}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA070
EOPID D_002BA070 = {1, 0x92, {ibGet: 0x338}, {ibSet: 0x338}, {ibLoad: 0x338}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA098
EOPID D_002BA098 = {9, 0x92, {ibGet: 0x340}, {ibSet: 0x340}, {ibLoad: 0x340}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA0C0
EOPID D_002BA0C0 = {9, 0x92, {ibGet: 0x350}, {ibSet: 0x350}, {ibLoad: 0x350}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA0E8
EOPID D_002BA0E8 = {9, 0x92, {ibGet: 0x360}, {ibSet: 0x360}, {ibLoad: 0x360}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA110
EOPID D_002BA110 = {0xa, 0x92, {ibGet: 0x370}, {ibSet: 0x370}, {ibLoad: 0x370}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA138
EOPID D_002BA138 = {0x12, 1, {}, {pfnMethod: RefCall180478}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA160
EOPID D_002BA160 = {0, 0x92, {ibGet: 0x1cc}, {ibSet: 0x1cc}, {ibLoad: 0x1cc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA188
EOPID D_002BA188 = {1, 0x92, {ibGet: 0x1c4}, {ibSet: 0x1c4}, {ibLoad: 0x1c4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA1B0
EOPID D_002BA1B0 = {0x2030, 0x92, {ibGet: 0x1d0}, {ibSet: 0x1d0}, {ibLoad: 0x1d0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA1D8
EOPID D_002BA1D8 = {1, 0x92, {ibGet: 0x1d4}, {ibSet: 0x1d4}, {ibLoad: 0x1d4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA200
EOPID D_002BA200 = {0x12, 0x400, {pfnLoad: RefGrab_SetStateAnim}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA228
EOPID D_002BA228 = {0x12, 0x400, {pfnLoad: RefGrab_FAddRsmg}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA250
EOPID D_002BA250 = {0x2003, 0x92, {ibGet: 0x1cc}, {ibSet: 0x1cc}, {ibLoad: 0x1cc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA278
EOPID D_002BA278 = {0x12, 1, {}, {pfnMethod: RefGrab_ReleasePlayer}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA2A0
EOPID D_002BA2A0 = {0x12, 1, {}, {pfnMethod: RefGrab_Trigger}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA2C8
EOPID D_002BA2C8 = {0x2002, 0x92, {ibGet: 0x1c0}, {ibSet: 0x1c0}, {ibLoad: 0x1c0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA2F0
EOPID D_002BA2F0 = {0x12, 0x400, {pfnLoad: RefSwarm_AddGroup}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA318
EOPID D_002BA318 = {0x2030, 0x92, {ibGet: 0x1c4}, {ibSet: 0x1c4}, {ibLoad: 0x1c4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA340
EOPID D_002BA340 = {0x103c, 0x12, {ibGet: 0x24}, {ibSet: 0x24}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA368
EOPID D_002BA368 = {0x103c, 0x12, {ibGet: 0x28}, {ibSet: 0x28}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA390
EOPID D_002BA390 = {0xa, 0x12, {ibGet: 0x40}, {ibSet: 0x40}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA3B8
EOPID D_002BA3B8 = {9, 0x12, {ibGet: 0x50}, {ibSet: 0x50}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA3E0
EOPID D_002BA3E0 = {0xa, 0x12, {ibGet: 0x60}, {ibSet: 0x60}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA408
EOPID D_002BA408 = {0xa, 0x12, {ibGet: 0x48}, {ibSet: 0x48}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA430
EOPID D_002BA430 = {1, 0x12, {ibGet: 0x68}, {ibSet: 0x68}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA458
EOPID D_002BA458 = {1, 2, {ibGet: 0x74}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA480
EOPID D_002BA480 = {1, 2, {ibGet: 0x78}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA4A8
EOPID D_002BA4A8 = {0x1064, 0x12, {ibGet: 0x80}, {ibSet: 0x80}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA4D0
EOPID D_002BA4D0 = {1, 0x12, {ibGet: 0x7c}, {ibSet: 0x7c}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA4F8
EOPID D_002BA4F8 = {0x2016, 0x12, {ibGet: 0x84}, {ibSet: 0x84}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA520
EOPID D_002BA520 = {0xa, 0x12, {ibGet: 0x88}, {ibSet: 0x88}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA548
EOPID D_002BA548 = {0xa, 0x12, {ibGet: 0x90}, {ibSet: 0x90}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA570
EOPID D_002BA570 = {0xa, 0x12, {ibGet: 0x98}, {ibSet: 0x98}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA598
EOPID D_002BA598 = {0, 2, {ibGet: 0xa0}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA5C0
EOPID D_002BA5C0 = {0x1065, 0x12, {ibGet: 0x6c}, {ibSet: 0x6c}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA5E8
EOPID D_002BA5E8 = {5, 0x12, {ibGet: 0x70}, {ibSet: 0x70}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA610
EOPID D_002BA610 = {0x12, 1, {}, {pfnMethod: RefSpendVehicleGunAmmo}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA638
EOPID D_002BA638 = {0x12, 0x400, {pfnLoad: RefAddVehicleWheel}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA660
EOPID D_002BA660 = {0x12, 0x400, {pfnLoad: RefAddVehicleGun}, {}, {cArg: 4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA688
EOPID D_002BA688 = {0x12, 0x400, {pfnLoad: RefAddVehicleAxle}, {}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA6B0
EOPID D_002BA6B0 = {0x2099, 1, {}, {pfnMethod: RefPgunFindVehicleGun}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA6D8
EOPID D_002BA6D8 = {0x2002, 0x92, {ibGet: 0x5a4}, {ibSet: 0x5a4}, {ibLoad: 0x5a4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA700
EOPID D_002BA700 = {0x2011, 0x92, {ibGet: 0x5a8}, {ibSet: 0x5a8}, {ibLoad: 0x5a8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA728
EOPID D_002BA728 = {0x1063, 0x22, {ibGet: 0x180}, {pmfSet: {0, -1, {SetVehicleState}}}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA750
EOPID D_002BA750 = {5, 0x82, {ibGet: 0x55c}, {}, {ibLoad: 0x55c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA778
EOPID D_002BA778 = {5, 2, {ibGet: 0x560}, {}, {}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA7A0
EOPID D_002BA7A0 = {0x207e, 0x92, {ibGet: 0x568}, {ibSet: 0x568}, {ibLoad: 0x568}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA7C8
EOPID D_002BA7C8 = {0, 0x92, {ibGet: 0x564}, {ibSet: 0x564}, {ibLoad: 0x564}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA7F0
EOPID D_002BA7F0 = {0x206f, 0x92, {ibGet: 0x56c}, {ibSet: 0x56c}, {ibLoad: 0x56c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA818
EOPID D_002BA818 = {5, 1, {}, {pfnMethod: RefCAmmoVehicle}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA840
EOPID D_002BA840 = {0x12, 1, {}, {pfnMethod: RefSetVehicleAmmo}, {cArg: 2}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA868
EOPID D_002BA868 = {0x12, 0x400, {pfnLoad: RefSetVehicleAmmoType}, {}, {cArg: 3}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA890
EOPID D_002BA890 = {0xe, 0x92, {ibGet: 0x59c}, {ibSet: 0x59c}, {ibLoad: 0x59c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA8B8
EOPID D_002BA8B8 = {0x1065, 0x92, {ibGet: 0x158}, {ibSet: 0x158}, {ibLoad: 0x158}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA8E0
EOPID D_002BA8E0 = {5, 0x92, {ibGet: 0x15c}, {ibSet: 0x15c}, {ibLoad: 0x15c}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA908
EOPID D_002BA908 = {0x206f, 0x92, {ibGet: 0x160}, {ibSet: 0x160}, {ibLoad: 0x160}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA930
EOPID D_002BA930 = {0x12, 1, {}, {pfnMethod: RefCallSlot2D0}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA958
EOPID D_002BA958 = {5, 0x92, {ibGet: 0x1f0}, {ibSet: 0x1f0}, {ibLoad: 0x1f0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA980
EOPID D_002BA980 = {0x10, 0x92, {ibGet: 0x1f4}, {ibSet: 0x1f4}, {ibLoad: 0x1f4}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA9A8
EOPID D_002BA9A8 = {0x10, 0x92, {ibGet: 0x1f8}, {ibSet: 0x1f8}, {ibLoad: 0x1f8}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA9D0
EOPID D_002BA9D0 = {0x1049, 0x92, {ibGet: 0x200}, {ibSet: 0x200}, {ibLoad: 0x200}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BA9F8
EOPID D_002BA9F8 = {0x10, 0x92, {ibGet: 0x1fc}, {ibSet: 0x1fc}, {ibLoad: 0x1fc}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BAA20
EOPID D_002BAA20 = {0x12, 1, {}, {pfnMethod: RefStartKeypad}, {cArg: 1}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BAA48
EOPID D_002BAA48 = {0x106c, 0x92, {ibGet: 0xe0}, {ibSet: 0xe0}, {ibLoad: 0xe0}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BAA70
EOPID D_002BAA70 = {0x106e, 0x92, {ibGet: 0x120}, {ibSet: 0x120}, {ibLoad: 0x120}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BAA98
EOPID D_002BAA98 = {0x2002, 0x100, {}, {}, {pmfLoad: {0, -1, {AddPzlinkTarget}}}, {}};

// data-ok: typed from RefGetPeopid, RefSetPeopid: 0X2BAAC0
EOPID D_002BAAC0 = {2, 0x100, {}, {}, {pmfLoad: {0, -1, {AddPzlinkTargetPos}}}, {}};
#endif

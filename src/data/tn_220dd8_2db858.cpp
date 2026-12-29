// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2DB858-0X2DB8A0 (piece data/tn_220dd8_2db858), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ActivateFollowCameraController();
extern "C" void DeactivateFollowCameraController();
extern "C" void ResetCplcy();
extern "C" void RevokeCplcy();
extern "C" void SetCplcy();
struct CPDEFI;
struct CPTN;
struct JOY;
void UpdateCptn(CPTN *pcptn, CPDEFI *pcpdefi, JOY *pjoy, float dt);
extern "C" void ResetFollowCameraController();

// data-ok: retail's bytes at 0X2DB858
void *g_vtableCptn[18] = {0, 0, 0, (void *)ResetFollowCameraController, 0, (void *)ActivateFollowCameraController, 0, (void *)DeactivateFollowCameraController, 0, (void *)SetCplcy, 0, (void *)RevokeCplcy, 0, (void *)UpdateCptn, 0, (void *)ResetCplcy, 0, 0};

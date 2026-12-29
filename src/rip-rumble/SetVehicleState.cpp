#include "types.h"
#include "vehicle.h"
#include "blot.h"
#include "clock.h"
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
void PlayBlotSpriteLabel(BLOT *, int);
void UpdateVehicleHpBlot(struct VEHICLE *vehicle);
struct AMB;
AMB *NewEmitter(s32 sfxid);
void VirtualRefPtr_Assign(void *, void *);
struct AMB;
void SetAmbRange(AMB *pamb, float lmMin, float lmMax);
struct AMB;
void PauseAmb(AMB *pamb);
void StopAmb(AMB *pamb, float fadeSeconds);
void SetVehicleAiState(struct VEHICLE *vehicle, s32 aiState);
void SetSmaGoalIfReachable(SMA *, int);
extern int g_aoidVehicleSmaGoal[];
}

extern "C" void SetVehicleState(VEHICLE *vehicle, int state)
{
    if (state == vehicle->state)
        return;
    switch (vehicle->state) {
    case VEHICLESTATE_Parked:
        if (vehicle->pblot != 0) {
            vehicle->pblot->Select(-1);
            PlayBlotSpriteLabel(vehicle->pblot, 0x34F);
            UpdateVehicleHpBlot(vehicle);
        }
        if (vehicle->sfxid != -1) {
            void *pamb = NewEmitter(vehicle->sfxid);
            SetEmitterUnpositioned((AMB *)pamb, vehicle);
            VirtualRefPtr_Assign((void **)&vehicle->pamb, pamb);
            SetAmbRange(vehicle->pamb, 500.0f, 1500.0f);
            PauseAmb(vehicle->pamb);
        }
        vehicle->state = state;
        break;
    case VEHICLESTATE_Ai:
        SetVehicleAiState(vehicle, VEHICLEAI_Off);
        vehicle->state = state;
        break;
    default:
        vehicle->state = state;
        break;
    }
    vehicle->tState = g_2dded0.t;
    void **ppamb;
    switch (state) {
    case VEHICLESTATE_Parked:
        if (vehicle->pblot != 0) {
            vehicle->pblot->Hide();
        }
        ppamb = (void **)&vehicle->pamb;
        if (*ppamb != 0) {
            StopAmb((AMB *)(*ppamb), 0.0f);
            VirtualRefPtr_Assign(ppamb, 0);
        }
        break;
    case VEHICLESTATE_Ai:
        SetVehicleAiState(vehicle, VEHICLEAI_Decide);
        break;
    case VEHICLESTATE_Destroyed:
        vehicle->HandleSpliceEvent(5, 0, 0, 0, 0);
        break;
    }
    if (vehicle->psma != 0 && vehicle->state != VEHICLESTATE_None)
        SetSmaGoalIfReachable(vehicle->psma, g_aoidVehicleSmaGoal[vehicle->state]);
}

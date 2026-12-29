/* SPDX-License-Identifier: GPL-3.0-or-later */
struct TANK;

/* SO::Update (UpdateSo) runs on the tank itself, then its own aim, field of view and fire */
struct TANK;
struct TANK;
struct TANK;
struct SO;
struct SO;
void UpdateSo(struct SO *pso);
void UpdateTankAim(struct TANK *self);
void UpdateTankFire(struct TANK *ptank);
void UpdateTankFov(struct TANK *ptank);

void UpdateTank(struct TANK *ptank) {
    UpdateSo((struct SO *)ptank);
    UpdateTankAim(ptank);
    UpdateTankFov(ptank);
    UpdateTankFire(ptank);
}

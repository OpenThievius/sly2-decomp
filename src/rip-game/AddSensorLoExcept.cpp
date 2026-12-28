// SPDX-License-Identifier: GPL-3.0-or-later
struct SENSOR;
struct LO;
extern "C" void AddSensorLo(struct SENSOR *sensor, struct LO *object);

/* Has the sensor watch an object unless it is the one to leave out. */
extern "C" void AddSensorLoExcept(SENSOR *sensor, void *excluded, LO *object)
{
    if (excluded != object)
        AddSensorLo(sensor, object);
}

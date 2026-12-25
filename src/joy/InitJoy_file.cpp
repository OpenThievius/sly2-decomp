// SPDX-License-Identifier: GPL-3.0-or-later
// The controller: its connection state machine, the reading of its buttons and sticks, and the repeating menu steps.
// Mode, step and button names: source:sly1-decomp pad_input.
// Retail 0X187150-0X188488: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "types.h"
#include "include_asm.h"
#include "joy.h"
#include "clock.h"
#include "cm.h"
#include "ps2inline.h"
#include "sly2.h"
#include "clq.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one

// JOY::joys, where the connection state machine is.
enum PadMode {
    PAD_MODE_OFF = 0,
    PAD_MODE_SEARCHING = 1, // identifying and setting up the controller, one step at a time
    PAD_MODE_WAITING = 2,   // a set-up request is in flight
    PAD_MODE_READY = 3      // the pad is read each frame
};

// JOY::joyk, how far the set-up has got, which is also what the pad can do.
enum PadStep {
    PAD_STEP_IDENTIFY = 0,
    PAD_STEP_DIGITAL = 1,   // buttons only
    PAD_STEP_ANALOG = 2,    // the sticks are read
    PAD_STEP_VIBRATION = 3, // the vibration motors are set up
    PAD_STEP_PRESSURE = 4   // the buttons report their pressure
};

// The pad library's answers and arguments.
enum PadSlotState { PAD_SLOT_DISCONNECTED = 0, PAD_SLOT_FINDCTP1 = 2, PAD_SLOT_STABLE = 6 };
enum PadRequestState { PAD_REQUEST_COMPLETE = 0, PAD_REQUEST_FAILED = 1, PAD_REQUEST_BUSY = 2 };
enum PadInfoKind { PAD_INFO_ID = 1, PAD_INFO_CURRENT_MODE_ID = 2 };
enum PadId { PAD_ID_DIGITAL = 4, PAD_ID_ANALOG = 7 };
#define PAD_MAIN_MODE_ANALOG 1
#define PAD_MAIN_MODE_LOCK 3
#define PAD_ACTUATOR_COUNT 2
#define PAD_ACTUATOR_ALIGN_BYTES 6
#define PAD_SETUP_TIMEOUT 2.0f
#define PAD_READ_TIMEOUT 2.0f

// The bytes of a pad report (scePadRead).
enum PadReportByte {
    PAD_REPORT_TYPE = 1,
    PAD_REPORT_BUTTONS_HIGH = 2, // active low
    PAD_REPORT_BUTTONS_LOW = 3,
    PAD_REPORT_RIGHT_X = 4,
    PAD_REPORT_RIGHT_Y = 5,
    PAD_REPORT_LEFT_X = 6,
    PAD_REPORT_LEFT_Y = 7,
    PAD_REPORT_PRESSURE = 8,
    PAD_REPORT_SIZE = 0x40
};

enum PadButton {
    PAD_BUTTON_UP = 0x1000,
    PAD_BUTTON_RIGHT = 0x2000,
    PAD_BUTTON_DOWN = 0x4000,
    PAD_BUTTON_LEFT = 0x8000
};
#define PAD_BUTTONS_DPAD (PAD_BUTTON_UP | PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN | PAD_BUTTON_LEFT)
#define PAD_BUTTONS_ALL 0xFFFF

// The sticks: the raw band a resting one reads in, and the reach each of four directions starts from.
#define STICK_RAW_CENTER_LOW 0x60
#define STICK_RAW_CENTER_HIGH 0xA0
#define STICK_DIRECTION_COUNT 4
#define STICK_START_REACH 0.75f
#define STICK_DEAD_ZONE 0.35f
#define STICK_SHORTEST_LENGTH 0.0001f

// The menu steps a held stick or d-pad repeats.
#define STEP_START_DEFLECTION 0.8f
#define STEP_HOLD_DEFLECTION 0.25f
#define STEP_LONGEST_INTERVAL 0.3333f
#define STEP_SHORTEST_INTERVAL 0.1f

#define CAMERA_ACTIVITY_INTERVAL 15.0f
#define CAMERA_ACTIVITY_INPUT 0xE

extern "C" CLOCK g_2dded0;

struct CODELIST;

extern "C" void SetJoyJoys__FP3JOY4JOYS4JOYK(JOY *, s32, s32);
extern "C" s32 FReadJoy__FP3JOY(JOY *);
extern "C" s32 FJoyButtonPeek(JOY *, s32);
extern "C" void ConsumeJoyButton(JOY *, s32);
extern "C" s32 FJoyButtonPressed(JOY *, s32);

extern "C" s32 scePadPortOpen(s32, s32, void *);
extern "C" s32 scePadEnterPressMode(s32, s32);
extern "C" s32 scePadGetState(s32, s32);
extern "C" s32 scePadInfoAct(s32, s32, s32, s32);
extern "C" s32 scePadInfoMode(s32, s32, s32, s32);
extern "C" s32 scePadInfoPressMode(s32, s32);
extern "C" s32 scePadRead(s32, s32, void *);
extern "C" s32 scePadSetActAlign(s32, s32, u8 *);
extern "C" s32 scePadSetMainMode(s32, s32, s32, s32);
extern "C" u8 func_00243388(s32, s32);
extern "C" void *memset(void *, int, unsigned int);
extern "C" float fabsf(float);

extern "C" void InitRumble__FP6RUMBLEii(RUMBLE *, int, int);
extern "C" void UpdateRumble__FP6RUMBLE(RUMBLE *);
extern "C" void TriggerRumbleRumk__FP6RUMBLE4RUMKf(RUMBLE *, s32, f32);

extern "C" void CopyAb__FPvT0Ui(void *, void *, unsigned int);
extern "C" void GetJoyXYDeflection__FP3JOYUcUcPfN23PUcT6PiP2LM(JOY *, u8, u8, f32 *, f32 *, f32 *, u8 *, u8 *, s32 *, LM *);
extern "C" void _MatchCodes__FP3JOYUs(CODELIST *, JOY *, unsigned short);
extern "C" s32 PpoSwFocusBase(void *);
extern "C" void bevy_camera_follow_activity(void *, s32, s32);

extern "C" CODELIST D_002DDEC0;
extern "C" char D_003DD490[];
// the record bevy_camera_follow_activity keeps (AddGuardSgs passes it too): its first word is the time of the last follow
struct CAMFOLLOW {
    f32 tLast;
};
extern "C" CAMFOLLOW D_002DEB30;

extern "C" void InitJoy(JOY *joy, s32 port, s32 slot) {
    SetJoyJoys__FP3JOY4JOYS4JOYK(joy, PAD_MODE_SEARCHING, PAD_STEP_IDENTIFY);
    joy->port = port;
    joy->slot = slot;
    scePadPortOpen(port, slot, joy);
    joy->fRumble = 1;
    joy->uDpad = 1.0f;
}

// Runs the connection state machine once a frame. Searching, it identifies the controller and sets it up one step at a time,
// waiting on each request; ready, it reads the pad. It starts over when the pad is gone or a set-up step takes two seconds.
extern "C" void UpdateJoy__FP3JOY(JOY *self) {
    u8 actuators[16];
    if (self->joys == PAD_MODE_OFF) {
        return;
    }
    s32 ready = 0;
    s32 padStatus = func_00243388(self->port, self->slot);
    if (padStatus == PAD_SLOT_STABLE || padStatus == PAD_SLOT_FINDCTP1) {
        ready = 1;
    }
    s32 currentStep = self->joyk;
    if (self->joys != PAD_MODE_READY && currentStep != PAD_STEP_IDENTIFY && PAD_SETUP_TIMEOUT <= g_2dded0.tReal - self->tJoys) {
        padStatus = PAD_SLOT_DISCONNECTED;
    }
    if (currentStep != PAD_STEP_IDENTIFY && padStatus == PAD_SLOT_DISCONNECTED) {
        SetJoyJoys__FP3JOY4JOYS4JOYK(self, PAD_MODE_SEARCHING, PAD_STEP_IDENTIFY);
    }
    if (!ready) {
        return;
    }
    s32 waiting = PAD_MODE_WAITING;
    s32 nextMode = self->joys;
    s32 nextStep = self->joyk;
    switch (nextMode) {
    case PAD_MODE_SEARCHING:
        switch (nextStep) {
        case PAD_STEP_IDENTIFY: {
            s32 padId = scePadInfoMode(self->port, self->slot, PAD_INFO_ID, 0);
            if (padId != 0) {
                s32 currentModeId = scePadInfoMode(self->port, self->slot, PAD_INFO_CURRENT_MODE_ID, 0);
                if (currentModeId > 0) {
                    padId = currentModeId;
                }
                if (padId == PAD_ID_DIGITAL || padId == PAD_ID_ANALOG) {
                    nextStep = PAD_STEP_DIGITAL;
                    nextMode = PAD_MODE_READY;
                    if (currentModeId != 0) {
                        nextMode = nextStep; // searching: a pad with a mode id has its analog mode locked next
                    }
                }
            }
            break;
        }
        case PAD_STEP_DIGITAL:
            nextMode = (scePadSetMainMode(self->port, self->slot, PAD_MAIN_MODE_ANALOG, PAD_MAIN_MODE_LOCK) == 1) ? waiting : nextStep;
            break;
        case PAD_STEP_ANALOG: {
            // The two vibration motors expected; a pad without them is used as it is.
            s32 count = scePadInfoAct(self->port, self->slot, -1, 0);
            if (count != nextStep
                || scePadInfoAct(self->port, self->slot, 0, 1) != nextMode
                || scePadInfoAct(self->port, self->slot, 0, 2) != nextStep
                || scePadInfoAct(self->port, self->slot, 0, 3) != 0
                || scePadInfoAct(self->port, self->slot, 1, 1) != nextMode
                || scePadInfoAct(self->port, self->slot, 1, 2) != nextMode
                || scePadInfoAct(self->port, self->slot, 1, 3) != nextMode) {
                nextMode = PAD_MODE_READY;
                break;
            }
            memset(actuators, 0xFF, PAD_ACTUATOR_ALIGN_BYTES);
            for (s32 actuatorIndex = 0; actuatorIndex < count; actuatorIndex++) {
                actuators[actuatorIndex] = actuatorIndex;
            }
            if (scePadSetActAlign(self->port, self->slot, actuators) == 1) {
                nextMode = PAD_MODE_WAITING;
            }
            break;
        }
        case PAD_STEP_VIBRATION:
            if (scePadInfoPressMode(self->port, self->slot) != nextMode) {
                nextMode = PAD_MODE_READY;
                break;
            }
            if (scePadEnterPressMode(self->port, self->slot) == 1) {
                nextMode = waiting;
            }
            break;
        }
        break;
    case PAD_MODE_WAITING:
        switch (scePadGetState(self->port, self->slot)) {
        case PAD_REQUEST_COMPLETE:
            switch (self->joyk) {
            case PAD_STEP_DIGITAL:
                nextStep = PAD_STEP_ANALOG;
                nextMode = PAD_MODE_SEARCHING;
                break;
            case PAD_STEP_ANALOG:
                nextStep = PAD_STEP_VIBRATION;
                nextMode = PAD_MODE_SEARCHING;
                break;
            case PAD_STEP_VIBRATION:
                nextStep = PAD_STEP_PRESSURE;
                nextMode = PAD_MODE_READY;
                break;
            default:
                nextStep = PAD_STEP_IDENTIFY;
                break;
            }
            break;
        case PAD_REQUEST_FAILED:
            nextMode = PAD_MODE_SEARCHING;
            break;
        case PAD_REQUEST_BUSY:
            break;
        default:
            nextStep = PAD_STEP_IDENTIFY;
            break;
        }
        break;
    case PAD_MODE_READY:
        if (FReadJoy__FP3JOY(self) != 0) {
            if (self->fRumble != 0 && self->joyk >= PAD_STEP_VIBRATION) {
                UpdateRumble__FP6RUMBLE(&self->rumble);
            }
        } else {
            nextMode = PAD_MODE_SEARCHING;
            nextStep = PAD_STEP_IDENTIFY;
        }
        break;
    }
    SetJoyJoys__FP3JOY4JOYS4JOYK(self, nextMode, nextStep);
}

// Moves the connection to a mode and step and stamps the time. Going back to PAD_STEP_IDENTIFY always means searching; becoming
// ready or leaving it forgets the buttons and the sticks.
// Retail: the four running pointers of the reset loop (0x1084, 0x1050, 0x1088, 0x1054, stride 8) are set up after the
// hoisted `lui %hi(g_2dded0)`, i.e. they come from loop.c strength reduction of an indexed loop over two arrays of
// {min, max} pairs, not from pointers in the source; the counter stays (`sltiu`, unsigned) for the exit test.
// The float zeros are `swc1` of one `mtc1 $zero` register, not `sw $zero`: chained assignments (the value of each
// inner assignment feeds the next store) give that; separate `= 0.0f` stores become `sw $zero`.
extern "C" void SetJoyJoys__FP3JOY4JOYS4JOYK(JOY *pjoy, s32 mode, s32 step)
{
    if (mode == pjoy->joys && step == pjoy->joyk)
        return;
    if (step == PAD_STEP_IDENTIFY) {
        pjoy->idPad = 0;
        mode = PAD_MODE_SEARCHING;
    }
    if (pjoy->joyk < PAD_STEP_VIBRATION && step >= PAD_STEP_VIBRATION)
        InitRumble__FP6RUMBLEii(&pjoy->rumble, pjoy->port, pjoy->slot);
    if ((pjoy->joyk == PAD_STEP_PRESSURE) ? (step != PAD_STEP_PRESSURE) : (step == PAD_STEP_PRESSURE))
        memset(pjoy->pressure, 0, sizeof(pjoy->pressure));
    if ((pjoy->joys == PAD_MODE_READY) ? (mode != PAD_MODE_READY) : (mode == PAD_MODE_READY)) {
        pjoy->tRead = 0;
        pjoy->field_0x1080 = 0;
        pjoy->field_0x104C = 0;
        pjoy->grfbtnPressed = 0;
        pjoy->grfbtnLatest = 0;
        pjoy->grfbtnHeld = PAD_BUTTONS_ALL;
        memset(pjoy->pressure, 0, sizeof(pjoy->pressure));
        pjoy->dirNavY = 0;
        pjoy->xStick = pjoy->yStick = pjoy->uStickLeft = 0.0f;
        pjoy->xStickRight = pjoy->yStickRight = pjoy->uStickRight = 0.0f;
        pjoy->dxStickLeft = pjoy->dyStickLeft = 0.0f;
        pjoy->dxStickRight = pjoy->dyStickRight = 0.0f;
        pjoy->dirNavX = 0;
        for (unsigned int direction = 0; direction < STICK_DIRECTION_COUNT; direction++) {
            pjoy->lmRight[direction].gMin = -STICK_START_REACH;
            pjoy->lmLeft[direction].gMin = -STICK_START_REACH;
            pjoy->lmRight[direction].gMax = STICK_START_REACH;
            pjoy->lmLeft[direction].gMax = STICK_START_REACH;
        }
    }
    pjoy->joys = mode;
    pjoy->joyk = step;
    pjoy->tJoys = g_2dded0.tReal;
}

/* the four directions a stick's limits are kept for, as x and y */
extern float D_FLT_002BE950[4][2];

static inline float Clamp(float value, float low, float high)
{
    if (value < low)
        return low;
    if (high < value)
        return high;
    return value;
}

/* A stick's two bytes as a deflection: its x and y on the unit circle times how far it is pushed (*magnitudeOut, 0 to 1), measured against the
   largest deflection seen in each of four directions (reaches, widened here), past a dead zone. The stick counts as centered until a
   read after the first finds it moved or out of the middle (*active) */
extern "C" void GetJoyXYDeflection__FP3JOYUcUcPfN23PUcT6PiP2LM(JOY *pjoy, u8 rawX, u8 rawY, float *xOut, float *yOut, float *magnitudeOut,
                                                               u8 *previousRawX, u8 *previousRawY, s32 *active, LM *reaches)
{
    float x, y;
    float length;   /* the deflection along one direction, then the length of (x, y) */
    float response; /* its share of the widest reach that way, then the result */

    if (!*active)
        *active = pjoy->tRead != 0.0f && (rawX != *previousRawX || rawY != *previousRawY || rawX < STICK_RAW_CENTER_LOW ||
                                          rawX > STICK_RAW_CENTER_HIGH || rawY < STICK_RAW_CENTER_LOW || rawY > STICK_RAW_CENTER_HIGH);
    if (*active) {
        x = (float)rawX * 2.0f * (1.0f / 255.0f) + -1.0f;
        y = 1.0f - (float)rawY * 2.0f * (1.0f / 255.0f);
    } else {
        x = y = 0.0f;
    }

    float furthest = 0.0f;
    for (u32 direction = 0; direction < STICK_DIRECTION_COUNT; direction++) {
        length = x * D_FLT_002BE950[direction][0] + y * D_FLT_002BE950[direction][1];
        float reach;
        if (length >= 0.0f) {
            if (reaches[direction].gMax < length)
                reaches[direction].gMax = length;
            reach = reaches[direction].gMax;
        } else {
            if (length < reaches[direction].gMin)
                reaches[direction].gMin = length;
            reach = reaches[direction].gMin;
        }
        response = length / reach;
        if (furthest < response)
            furthest = response;
    }

    response = Clamp((furthest - STICK_DEAD_ZONE) * 2.0f, 0.0f, 1.0f);
    *magnitudeOut = response;
    length = Sqrt(x * x + y * y);
    if (length > STICK_SHORTEST_LENGTH) {
        *xOut = response * x / length;
        *yOut = response * y / length;
    } else {
        *xOut = *yOut = 0.0f;
    }
    *previousRawX = rawX;
    *previousRawY = rawY;
}

// Reads the pad: the buttons down and newly pressed, the pressure bytes, both sticks and their speeds. The d-pad stands in for the
// left stick. Gives 0 when the controller's type changed or no read has worked for two seconds.
extern "C" s32 FReadJoy__FP3JOY(JOY *self)
{
    u8 report[PAD_REPORT_SIZE];
    s32 connected;
    s32 previousButtons;
    float previousX, previousY, previousRightX, previousRightY;

    connected = 1;
    memset(report, 0, PAD_REPORT_SIZE);
    if (scePadRead(self->port, self->slot, report) > 0) {
        previousButtons = self->grfbtnLatest;
        s32 buttons = ((report[PAD_REPORT_BUTTONS_HIGH] << 8) | report[PAD_REPORT_BUTTONS_LOW]) ^ PAD_BUTTONS_ALL;
        s32 held = self->grfbtnHeld;
        self->grfbtnPressed = buttons & ~previousButtons & ~held;
        self->grfbtnHeld = held & buttons;
        self->grfbtnLatest = buttons;
        if (self->idPad != 0) {
            if (self->idPad != report[PAD_REPORT_TYPE]) connected = 0;
        }
        self->idPad = report[PAD_REPORT_TYPE];
        if (self->joyk == PAD_STEP_PRESSURE)
            CopyAb__FPvT0Ui(self->pressure, report + PAD_REPORT_PRESSURE, sizeof(self->pressure));
        previousX = self->xStick;
        previousY = self->yStick;
        previousRightX = self->xStickRight;
        previousRightY = self->yStickRight;
        if (self->joyk >= PAD_STEP_ANALOG) {
            GetJoyXYDeflection__FP3JOYUcUcPfN23PUcT6PiP2LM(self, report[PAD_REPORT_LEFT_X], report[PAD_REPORT_LEFT_Y], &self->xStick, &self->yStick,
                                                                   &self->uStickLeft, &self->field_0x1048, &self->field_0x1049, &self->field_0x104C, self->lmLeft);
            GetJoyXYDeflection__FP3JOYUcUcPfN23PUcT6PiP2LM(self, report[PAD_REPORT_RIGHT_X], report[PAD_REPORT_RIGHT_Y], &self->xStickRight, &self->yStickRight,
                                                                   &self->uStickRight, &self->field_0x107C, &self->field_0x107D, &self->field_0x1080, self->lmRight);
        } else {
            float zero = 0.0f;
            self->uStickLeft = zero;
            self->yStick = zero;
            self->xStick = zero;
            self->uStickRight = zero;
            self->yStickRight = zero;
            self->xStickRight = zero;
        }
        if (B_002DDF40.ccpr == 0 || B_002DDF40.acpr[0].pcplcy != &B_002DDF40.cpman) {
            if ((self->grfbtnLatest & PAD_BUTTONS_DPAD) != 0) {
                float zero = 0.0f;
                self->uStickLeft = zero;
                self->yStick = zero;
                self->xStick = zero;
                if ((self->grfbtnLatest & PAD_BUTTON_LEFT) != 0) {
                    self->xStick = -self->uDpad;
                } else if ((self->grfbtnLatest & PAD_BUTTON_RIGHT) != 0) {
                    self->xStick = self->uDpad;
                }
                if ((self->grfbtnLatest & PAD_BUTTON_UP) != 0) {
                    self->yStick = self->uDpad;
                } else if ((self->grfbtnLatest & PAD_BUTTON_DOWN) != 0) {
                    self->yStick = -self->uDpad;
                }
                if (self->xStick * self->yStick != 0.0f) {
                    self->xStick = self->xStick * Sqrt(0.5f);
                    self->yStick = self->yStick * Sqrt(0.5f);
                }
                self->uStickLeft = 1.0f;
            }
        }
        self->dxStickLeft = (self->xStick - previousX) / g_2dded0.dtReal;
        self->dyStickLeft = (self->yStick - previousY) / g_2dded0.dtReal;
        self->dxStickRight = (self->xStickRight - previousRightX) / g_2dded0.dtReal;
        self->dyStickRight = (self->yStickRight - previousRightY) / g_2dded0.dtReal;
        _MatchCodes__FP3JOYUs(&D_002DDEC0, self, previousButtons & PAD_BUTTONS_ALL);
        self->tRead = g_2dded0.tReal;
        if (self->grfbtnLatest != 0 || self->uStickLeft != 0.0f || self->uStickRight != 0.0f) {
            self->tInput = g_2dded0.tReal;
            self->dtIdle = 0;
            if (g_2dded0.tReal - D_002DEB30.tLast > CAMERA_ACTIVITY_INTERVAL) {
                bevy_camera_follow_activity(&D_002DEB30, CAMERA_ACTIVITY_INPUT, PpoSwFocusBase(D_003DD490));
                D_002DEB30.tLast = g_2dded0.tReal;
            }
        } else {
            self->dtIdle = (s32)(g_2dded0.tReal - self->tInput);
        }
    } else {
        if (g_2dded0.tReal - self->tRead >= PAD_READ_TIMEOUT) connected = 0;
    }
    return connected;
}

// Which of the buttons went down, taking the presses so that no other reader sees them.
extern "C" s32 FJoyButtonPressed(JOY *joy, s32 mask) {
    s32 pressed = FJoyButtonPeek(joy, mask);
    ConsumeJoyButton(joy, mask);
    return pressed;
}

extern "C" s32 FJoyButtonPeek(JOY *joy, s32 mask) {
    return joy->grfbtnPressed & mask;
}

// Takes the presses; a button still down counts as held until it is let go.
extern "C" void ConsumeJoyButton(JOY *joy, s32 mask) {
    joy->grfbtnPressed = joy->grfbtnPressed & ~mask;
    joy->grfbtnHeld = joy->grfbtnHeld | (joy->grfbtnLatest & mask);
}

// Forgets that the buttons are down.
extern "C" void func_00187E08(JOY *joy, s32 mask) {
    s32 others = ~mask;

    joy->grfbtnLatest = joy->grfbtnLatest & others;
    joy->grfbtnHeld = joy->grfbtnHeld & others;
}

extern "C" void TriggerJoyRumbleRumk__FP3JOY4RUMKf(JOY *pjoy, s32 rumk, f32 duration) {
    if ((pjoy->fRumble != 0) && (pjoy->joyk >= PAD_STEP_VIBRATION) && (pjoy->joys == PAD_MODE_READY)) {
        TriggerRumbleRumk__FP6RUMBLE4RUMKf(&pjoy->rumble, rumk, duration);
    }
}

INCLUDE_ASM(0X187E70);

// 0x187E78 ResetJoyNav
extern "C" void func_00187E78(JOY *joy)
{
    joy->dirNavX = 0;
    joy->dirNavY = 0;
}

// The menu step along x, -1, 0 or 1: one when the d-pad or left stick is first pushed, then repeats, each a third sooner.
extern "C" s32 UpdateJoyNavX(JOY *self)
{
    float interval;
    float baseTime;
    if (self->dirNavX == 0) {
        s32 pressed = FJoyButtonPressed(self, PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT);
        if (pressed & PAD_BUTTON_LEFT) {
            self->dirNavX = -1;
        } else if (pressed & PAD_BUTTON_RIGHT) {
            self->dirNavX = 1;
        } else if (STEP_START_DEFLECTION <= self->uStickLeft) {
            float alongMagnitude = fabsf(self->xStick);
            float acrossMagnitude = fabsf(self->yStick);
            if (acrossMagnitude < alongMagnitude) {
                if (self->xStick < 0.0f) {
                    self->dirNavX = -1;
                } else {
                    self->dirNavX = 1;
                }
            }
        }
        if (self->dirNavX == 0)
            goto done;
        interval = STEP_LONGEST_INTERVAL;
        self->dtNavX = interval;
        baseTime = g_2dded0.tReal;
    } else {
        s32 stillHeld = 0;
        if (self->dirNavX < 0) {
            if (self->grfbtnLatest & PAD_BUTTON_LEFT) {
                stillHeld = 1;
            } else if (STEP_HOLD_DEFLECTION <= self->uStickLeft) {
                float alongMagnitude = fabsf(self->xStick);
                float acrossMagnitude = fabsf(self->yStick);
                if (acrossMagnitude < alongMagnitude) {
                    if (self->xStick < 0.0f) stillHeld = 1;
                }
            }
        } else {
            if (self->grfbtnLatest & PAD_BUTTON_RIGHT) {
                stillHeld = 1;
            } else if (STEP_HOLD_DEFLECTION <= self->uStickLeft) {
                float alongMagnitude = fabsf(self->xStick);
                float acrossMagnitude = fabsf(self->yStick);
                if (acrossMagnitude < alongMagnitude) {
                    if (0.0f < self->xStick) stillHeld = 1;
                }
            }
        }
        if (stillHeld == 0) {
            self->dirNavX = 0;
            goto done;
        }
        if (self->tNavX <= g_2dded0.tReal) {
            float minimumInterval = STEP_SHORTEST_INTERVAL;
            float maximumInterval = STEP_LONGEST_INTERVAL;
            float scaledInterval = (self->dtNavX + self->dtNavX) * (1.0f / 3.0f);
            if (scaledInterval < minimumInterval) {
                interval = minimumInterval;
            } else if (maximumInterval < scaledInterval) {
                interval = maximumInterval;
            } else {
                interval = scaledInterval;
            }
            self->dtNavX = interval;
            baseTime = g_2dded0.tReal;
        } else {
            return 0;
        }
    }
    self->tNavX = baseTime + interval;
done:
    return self->dirNavX;
}

// The same along y, up being -1.
extern "C" s32 UpdateJoyNavY(JOY *self)
{
    float interval;
    float baseTime;
    if (self->dirNavY == 0) {
        s32 pressed = FJoyButtonPressed(self, PAD_BUTTON_UP | PAD_BUTTON_DOWN);
        if (pressed & PAD_BUTTON_UP) {
            self->dirNavY = -1;
        } else if (pressed & PAD_BUTTON_DOWN) {
            self->dirNavY = 1;
        } else if (STEP_START_DEFLECTION <= self->uStickLeft) {
            float alongMagnitude = fabsf(self->yStick);
            float acrossMagnitude = fabsf(self->xStick);
            if (acrossMagnitude < alongMagnitude) {
                if (0.0f < self->yStick) {
                    self->dirNavY = -1;
                } else {
                    self->dirNavY = 1;
                }
            }
        }
        if (self->dirNavY == 0)
            goto done;
        interval = STEP_LONGEST_INTERVAL;
        self->dtNavY = interval;
        baseTime = g_2dded0.tReal;
    } else {
        s32 stillHeld = 0;
        if (self->dirNavY < 0) {
            if (self->grfbtnLatest & PAD_BUTTON_UP) {
                stillHeld = 1;
            } else if (STEP_HOLD_DEFLECTION <= self->uStickLeft) {
                float alongMagnitude = fabsf(self->yStick);
                float acrossMagnitude = fabsf(self->xStick);
                if (acrossMagnitude < alongMagnitude) {
                    if (0.0f < self->yStick) stillHeld = 1;
                }
            }
        } else {
            if (self->grfbtnLatest & PAD_BUTTON_DOWN) {
                stillHeld = 1;
            } else if (STEP_HOLD_DEFLECTION <= self->uStickLeft) {
                float alongMagnitude = fabsf(self->yStick);
                float acrossMagnitude = fabsf(self->xStick);
                if (acrossMagnitude < alongMagnitude) {
                    if (self->yStick < 0.0f) stillHeld = 1;
                }
            }
        }
        if (stillHeld == 0) {
            self->dirNavY = 0;
            goto done;
        }
        if (self->tNavY <= g_2dded0.tReal) {
            float minimumInterval = STEP_SHORTEST_INTERVAL;
            float maximumInterval = STEP_LONGEST_INTERVAL;
            float scaledInterval = (self->dtNavY + self->dtNavY) * (1.0f / 3.0f);
            if (scaledInterval < minimumInterval) {
                interval = minimumInterval;
            } else if (maximumInterval < scaledInterval) {
                interval = maximumInterval;
            } else {
                interval = scaledInterval;
            }
            self->dtNavY = interval;
            baseTime = g_2dded0.tReal;
        } else {
            return 0;
        }
    }
    self->tNavY = baseTime + interval;
done:
    return self->dirNavY;
}

INCLUDE_ASM(0X188328);

struct SLOTHEAP;
extern "C" {
s32 CreateSlotheapSwAlign(SLOTHEAP *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern SLOTHEAP B_004520A8;
extern SLOTHEAP B_004520D0;
extern SLOTHEAP B_004520F8;
extern SLOTHEAP B_00452120;
extern SLOTHEAP B_00452148;
extern SLOTHEAP B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void func_00188330(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" void func_00188468(void) {
    func_00188330(1, STATIC_INIT_PRIORITY);
}

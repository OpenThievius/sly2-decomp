struct JOY;
extern "C" int FButtonPressedWithin(JOY *pjoy, unsigned int grfbtn, float dt);
int FVjoyButtonPressed(JOY *pjoy, int grfbtn) {
    return FButtonPressedWithin(pjoy, grfbtn, 0.0f) != 0;
}

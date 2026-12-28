extern "C" void SetJtJtcs(int, int);
extern "C" void ClearJtJtcs(int pjt)
{
    SetJtJtcs(pjt, -1);
}
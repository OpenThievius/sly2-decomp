extern "C" void SetJtJtcs(int, int);
void ClearJtJtcs(int pjt)
{
    SetJtJtcs(pjt, -1);
}
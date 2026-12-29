struct SLY;
extern "C" void SetJtJtcs(SLY *psly, int jtcs);
extern "C" void ClearJtJtcs(SLY *pjt)
{
    SetJtJtcs(pjt, -1);
}
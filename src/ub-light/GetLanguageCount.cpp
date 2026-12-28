extern "C" void GetLanguageSet(int *languageCount, int *languageList);
extern "C" int GetLanguageCount()
{
    int languageCount;
    GetLanguageSet(&languageCount, 0);
    return languageCount;
}

struct Pair { int first; int second; };
extern "C" int FAppendTaskRequest(int unused, Pair *apair, int cpairMax, int *pcpair, int first, int second)
{
    int ipair = *pcpair;
    int cpair = ipair + 1;
    if (ipair < cpairMax) {
        *pcpair = cpair;
        Pair *ppair = &apair[ipair];
        ppair->first = first;
        ppair->second = second;
        return 1;
    }
    return 0;
}

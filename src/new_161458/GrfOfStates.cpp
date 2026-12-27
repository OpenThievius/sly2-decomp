extern "C" {
int GrfOfState(int);

int GrfOfStates(int count, int *states) {
    int flags = 0;
    for (int index = 0; index < count; index++) {
        flags |= GrfOfState(states[index]);
    }
    return flags;
}
}

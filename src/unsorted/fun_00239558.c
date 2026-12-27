// Word search over [start, end], returning the first word equal to value only if it is below end (else 0). Both exits (found, or past end)
// share one final `start < end ? start : 0`.
int *func_00239558(int *start, int *end, int value)
{
    while (*start != value && start < end) {
        start++;
    }
    return start < end ? start : 0;
}

int func_002345B8(int character);
int StricmpPchz(const char *left, const char *right)
{
    while (*left != 0 && func_002345B8(*left) == func_002345B8(*right)) {
        left++;
        right++;
    }
    return func_002345B8(*(const unsigned char *)left) - func_002345B8(*(const unsigned char *)right);
}

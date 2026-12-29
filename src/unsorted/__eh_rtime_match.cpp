// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
struct EhInfo {
    void *match;
};
typedef void *(*EhMatcher)(void *, void *, void *);
void *__get_eh_info();

extern "C" int __eh_rtime_match(void *runtimeType) {
    EhInfo *info = *(EhInfo **)__get_eh_info();
    EhMatcher matcher = (EhMatcher)info->match;
    if (matcher == 0)
        return 0;
    void *result = matcher(info, runtimeType, 0);
    return result != 0;
}
}

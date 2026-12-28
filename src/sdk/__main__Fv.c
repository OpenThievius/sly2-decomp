extern void _RunCtorList(void);
extern int B_0045022C;
int __main__Fv(void) {
    if (B_0045022C != 0) {
        return 1;
    }
    B_0045022C = 1;
    _RunCtorList();
}

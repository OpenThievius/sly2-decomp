void func_002394B8(void);
void _FindSyscallTable(void);
void InitAlarm(void);
int InitAlarmTimer(int);
int StartAlarmTimer(void);
int func_00235388(void);
void InitExecPS2(void);
void func_0023B290(void);
void func_0023A8E8(void);
void func_002396C0(void)
{
    func_002394B8();
    _FindSyscallTable();
    InitAlarm();
    InitAlarmTimer(2);
    StartAlarmTimer();
    func_00235388();
    InitExecPS2();
    func_0023B290();
    func_0023A8E8();
}

#include "types.h"
extern "C" {
struct SortNode_239E68 { SortNode_239E68 *next; SortNode_239E68 *prev; s32 pad[2]; u64 a; u64 b; u64 c; };
struct SortList_2C5A30 { u8 unknown_0x0[0x18]; SortNode_239E68 *head; };
extern SortList_2C5A30 g_alarmpool;
void InsertTimerAlarm(SortNode_239E68 *node) {
    SortNode_239E68 *prev = 0;
    SortNode_239E68 *cur = g_alarmpool.head;
    u64 key = node->c + node->a - node->b;
    while (cur != 0 && key >= cur->c + cur->a - cur->b) {
        prev = cur;
        cur = prev->next;
    }
    node->prev = prev;
    node->next = cur;
    if (cur != 0) {
        cur->prev = node;
    }
    if (prev != 0) {
        prev->next = node;
        return;
    }
    g_alarmpool.head = node;
}
}

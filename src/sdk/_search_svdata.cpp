#include "types.h"
extern "C" {
struct Node_236F48 { int key; u8 unknown_0x4[0x34]; Node_236F48 *next; };
struct Group_236F48 { u8 unknown_0x0[8]; Node_236F48 *head; u8 unknown_0xC[8]; Group_236F48 *next; };
struct Owner_236F48 { u8 unknown_0x0[0x28]; Group_236F48 *groups; };
Node_236F48 *_search_svdata(int key, Owner_236F48 *owner) {
    for (Group_236F48 *group = owner->groups; group != 0; group = group->next) {
        for (Node_236F48 *node = group->head; node != 0; node = node->next) {
            if (node->key == key) {
                return node;
            }
        }
    }
    return 0;
}
}

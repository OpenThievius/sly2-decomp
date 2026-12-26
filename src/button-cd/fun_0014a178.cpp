#include "sly2.h"
#include "goalpatrol.h"
void func_0014A178(PATH *self, int a, int b)
{
    int count = self->cnode;
    if (count < 0x100) {
        PATHNODE *entry = &self->anode[count];
        entry->kind = a;
        entry->field_0x4 = b;
        self->cnode += 1;
    }
}

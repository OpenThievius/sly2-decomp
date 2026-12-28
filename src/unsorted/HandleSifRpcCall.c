#include "types.h"
struct Source {
    int word0;
    int word4;
    int word8;
    int wordC;
    int word10;
    int word14;
    int word18;
    int word1C;
    int word20;
    int word24;
    int word28;
    int word2C;
    int word30;
    struct Destination *destination;
};
struct Queue {
    int handle;
    int busy;
    int word8;
    sptr head;
    sptr tail;
};
struct Destination {
    int word0;
    int word4;
    int word8;
    int wordC;
    int word10;
    int word14;
    int word18;
    int word1C;
    int word20;
    int word24;
    int word28;
    int word2C;
    int word30;
    int word34;
    int word38;
    sptr next;
    struct Queue *queue;
};
extern int iWakeupThread(int handle, struct Destination *destination, struct Queue *queue);
void HandleSifRpcCall(struct Source *source)
{
    struct Destination *destination = source->destination;
    struct Queue *queue = destination->queue;
    int first;
    int second;
    if (queue->head == 0) {
        queue->head = (sptr)destination;
    } else {
        ((struct Destination *)queue->tail)->next = (sptr)destination;
    }
    queue->tail = (sptr)destination;
    /* source->word14 and word1C are read before the stores to destination */
    first = source->word14;
    second = source->word1C;
    destination->word20 = first;
    destination->word1C = second;
    destination->word24 = source->word20;
    destination->wordC = source->word24;
    destination->word28 = source->word28;
    destination->word2C = source->word2C;
    destination->word30 = source->word30;
    destination->word34 = source->word10;
    if (queue->handle >= 0 && queue->busy == 0) {
        iWakeupThread(queue->handle, destination, queue);
    }
}

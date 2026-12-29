struct GlobalObjectNode {
    int first;
    int second;
    int object;
    int objectCopy;
    int third;
    GlobalObjectNode *next;
};
extern "C" {
extern GlobalObjectNode *g_pglobalobjectFirst;
void RegisterGlobalObject(int object, GlobalObjectNode *node) {
    node->object = object;
    node->objectCopy = object;
    node->second = 0;
    node->first = 0;
    node->third = 0;
    node->next = g_pglobalobjectFirst;
    g_pglobalobjectFirst = node;
}
}

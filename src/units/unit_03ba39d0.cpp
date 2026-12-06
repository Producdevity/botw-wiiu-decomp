namespace {
struct Node;
struct NodeClass {
    char unknown_0[0x34];
    void (*visit)(Node*);
};
struct Node {
    char unknown_0[0xC];
    Node* next;
    char unknown_10[4];
    NodeClass* node_class;
};
struct Owner {
    char unknown_0[8];
    Node* first;
    char unknown_c[4];
    int count;
};
} // namespace

extern "C" void fn_03ba373c(void* self) {
    Node* node = ((Owner*)self)->first;
    if (node != 0) {
        do {
            Node* current = node;
            current->node_class->visit(current);
            node = current->next;
        } while (node != 0);
    }
    ((Owner*)self)->count = 0;
}

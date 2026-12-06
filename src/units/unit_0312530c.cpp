struct HandleSlot {
    bool locked;
    unsigned char unknown_1[15];
    unsigned int handle;
    unsigned char unknown_14[4];
    short first;
    short second;
};
typedef char HandleSlotSize[sizeof(HandleSlot) == 28 ? 1 : -1];

extern "C" void fn_030b0cb8(unsigned int* destination, const unsigned int* source);

extern "C" void fn_03124a4c(HandleSlot* slot, const unsigned int* handle) {
    if (slot->locked)
        return;
    fn_030b0cb8(&slot->handle, handle);
    slot->second = -1;
    slot->first = -1;
}

extern "C" void* fn_03124edc(void* p) { return (char*)p + 24; }

namespace {
struct Node;
struct NodeVtable {
    char unknown_0[0x14];
    int (*visit)(void*, int);
};
struct Node {
    char unknown_0[8];
    void* next;
    NodeVtable* vtable;
};
} // namespace

extern "C" void fn_03124f38(void* head, int argument) {
    void* node = head;
    if (node != 0) {
        do {
            ((Node*)node)->vtable->visit(node, argument);
            node = ((Node*)node)->next;
        } while (node != 0);
    }
}

extern "C" unsigned data_1054b288;

extern "C" float data_1054b28c;

extern "C" float data_1054b290;

extern "C" unsigned data_1054b294;

extern "C" const float data_10283ed4;

extern "C" const float data_10283ed8;

extern "C" void fn_0312530c() {
    data_1054b288 = 0;
    data_1054b28c = data_10283ed4;
    data_1054b290 = data_10283ed8;
    data_1054b294 = 0x8004efu;
}

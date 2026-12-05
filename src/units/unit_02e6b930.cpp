#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_1021746c;

extern "C" void fn_02e6b6dc(void* self) {
    void* object = self;
    if (object != 0 || (object = fn_0308e578(0xCU)) != 0) {
        *(int*)((char*)object + 0) = 0;
        *(int*)((char*)object + 4) = 0;
        *(int**)((char*)object + 8) = &data_1021746c;
    }
}

extern "C" void fn_02e6b728(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e6b73c(void* object, int value, int index) {
    *(int*)object = value;
    *(int*)((char*)object + 4) = index;
}

extern "C" int fn_02e6b748(int* self, int index) {
    if (index == 0)
        return self[0];
    if (index == 1)
        return self[1];
    return 0;
}

extern "C" int fn_02e6b748(int*, int);

extern "C" void fn_03c49e20(void*, void*);

struct Container;

struct OwnedListNode;

extern "C" void fn_03c49ea8(void*, OwnedListNode*);

namespace {
struct Entry {
    char padding_0[0xC];
    OwnedListNode* node;
};
struct Node {
    char padding_0[0xC];
    Container* container;
};
} // namespace

extern "C" void fn_02e6b864(int* table, int index, void* list) {
    Entry* entry = (Entry*)fn_02e6b748(table, index);
    if (entry != 0) {
        OwnedListNode* node = entry->node;
        Container* container = ((Node*)node)->container;
        if (container != 0) {
            fn_03c49ea8(container, node);
        }
        fn_03c49e20(list, entry->node);
    }
}

#include "botw/ghs_intrinsics.h"
#include "botw/intrusive_list.h"

extern "C" void* fn_0308e4c8(void* heap, unsigned size, int alignment, unsigned mode);

extern "C" void* fn_0308e578(unsigned size) { return fn_0308e4c8(0, size, 4, 1); }

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment) {
    return fn_0308e4c8(heap, size, alignment, 1);
}

struct Opaque_0308e7c8 {
    Opaque_0308e7c8* prev;
    Opaque_0308e7c8* next;
};

extern "C" void fn_0308e7c8(Opaque_0308e7c8* node, Opaque_0308e7c8* inserted) {
    Opaque_0308e7c8* next = node->next;
    node->next = inserted;
    inserted->prev = node;
    inserted->next = next;
    if (next)
        next->prev = inserted;
}

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

typedef char ListLinkSize[sizeof(ListLink) == 8 ? 1 : -1];

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link) {
    ListLink* successor = predecessor->next;
    predecessor->next = link;
    link->previous = predecessor;
    link->next = successor;
    if (successor)
        successor->previous = link;
}

extern "C" void fn_0308e808(ListLink* link) {
    ListLink* next = link->next;
    if (next) {
        ListLink*& previous = link->previous;
        next->previous = previous;
    }
    __memory_changed();
    ListLink* previous = link->previous;
    if (previous)
        previous->next = link->next;
    link->next = link->previous = 0;
}

struct IndexedNode {
    void* data;
    IndexedNode* next;
};

struct IndexedList {
    void* data;
    IndexedNode* first;
    unsigned int count;
};

extern "C" IndexedNode* fn_0308e8a0(const IndexedList* list, int index) {
    if ((unsigned int)index < list->count) {
        IndexedNode* node = list->first;
        for (int i = 0; i < index; ++i) {
            node = node->next;
        }
        return node;
    }
    return 0;
}

struct ListLink;

extern "C" void fn_0308e808(ListLink* link);

extern "C" ListLink* fn_0308e8d0(void* list) {
    if (*(int*)((char*)list + 8) > 0) {
        ListLink* link = *(ListLink**)list;
        fn_0308e808(link);
        --*(int*)((char*)list + 8);
        return link;
    }
    return 0;
}

extern "C" ListLink* fn_0308e924(void* list) {
    if (*(int*)((char*)list + 8) > 0) {
        ListLink* link = *(ListLink**)((char*)list + 4);
        fn_0308e808(link);
        --*(int*)((char*)list + 8);
        return link;
    }
    return 0;
}

extern "C" void fn_0308e9e8(IntrusiveList* list) {
    IntrusiveListNode* node = list->root.next;
    while (node != &list->root) {
        IntrusiveListNode* current = node;
        node = node->next;
        current->prev = 0;
        current->next = 0;
    }
    list->root.prev = &list->root;
    list->root.next = &list->root;
    list->count = 0;
}

struct SizedRange {
    int position;
    int size;
    void* data;
};

extern "C" void fn_0308ea24(SizedRange* range, int size, void* data) {
    if (size > 0 && data != 0) {
        range->position = 0;
        range->data = data;
        range->size = size;
    }
}

typedef int s32;

extern "C" int fn_0308e60c(int, void*, int, void*);

struct SizedRange;

extern "C" void fn_0308ea24(SizedRange*, int, void*);

extern "C" s32 data_1025e780;

extern "C" s32 fn_0308ea48(struct SizedRange* range, s32 count, void* heap, s32 alignment) {
    s32 storage;

    if (count > 0) {
        storage = fn_0308e60c(count * 4, heap, alignment, &data_1025e780);
        if (storage != 0) {
            fn_0308ea24(range, count, (void*)storage);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_0308e6d4(void* memory);

struct OwnedBuffer {
    int size;
    int capacity;
    void* data;
};

extern "C" void fn_0308ead0(OwnedBuffer* buffer) {
    if (buffer->data != 0) {
        fn_0308e6d4(buffer->data);
        buffer->data = 0;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}

extern "C" void fn_0308ecec(void*);

extern "C" void fn_0308edcc(void*);

namespace {
struct Node {
    unsigned char padding_0[4];
    Node* child;
    Node* next;
};
} // namespace

extern "C" void fn_0308edcc(void* node) {
    Node* current = ((Node*)node)->child;
    if (current != 0) {
        do {
            Node* entry = current;
            current = current->next;
            fn_0308edcc(entry);
            fn_0308ecec(entry);
        } while (current != 0);
    }
}

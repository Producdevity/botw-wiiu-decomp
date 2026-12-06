#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

struct ListNode {
    ListNode* next;
};

extern "C" ListNode* data_105cab3c;

extern "C" void fn_0420ce6c(ListNode* node) {
    if (node->next != 0) {
        return;
    }
    ListNode* head = data_105cab3c;
    if (node == head) {
        return;
    }
    data_105cab3c = node;
    node->next = head;
}

// Observed behavior: count bytes before a zero terminator using pointer difference. Original types
// and names are unknown.
extern "C" unsigned fn_0420f020(const char* text) {
    const char* end = text;
    while (*end)
        ++end;
    return end - text;
}

extern "C" void* fn_0434d1d8(void*, int, unsigned int);

extern "C" void fn_04211384(void* buffer, unsigned int size) { fn_0434d1d8(buffer, 0, size); }

extern "C" void fn_04211a40() {}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104863d8, data_10498a8c, data_10418020, Token,
                            data_104863d4, data_10491348, data_10418010, Token, data_104863cc,
                            data_1049134c, data_10418000);

extern "C" bool fn_04212600(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_10418078[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" void fn_04212988(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_10418078;
            (*(const void**)((char*)object + 24)) = table;
        }
        fn_030bb614((char*)object + 168, 2U);
        fn_030bbd6c(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned fn_04213394(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" unsigned fn_04213638(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" int fn_04213640(void* object) {
    return (*(int*)((char*)object + 28)) + (*(int*)((char*)object + 32));
}

extern "C" unsigned fn_04213650(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" unsigned fn_04213658(void* p) { return *(unsigned*)((char*)p + 160); }

extern "C" unsigned fn_04213660(void* p) {
    if (*(unsigned*)((char*)p + 164))
        return *(unsigned*)((char*)p + 148);
    return 0;
}

typedef unsigned short u16;

namespace {
struct LockedFlagsTarget {
    char unknown_0[0x54];
    char lock[0x3C];
    u16 flags;
};
} // namespace

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_042136a4(void* self) {
    LockedFlagsTarget* object = static_cast<LockedFlagsTarget*>(self);
    if (object->flags & 1) {
        void* lock = object->lock;
        fn_030bb668(lock);
        if (lock != 0) {
            fn_030bb69c(lock);
        }
    }
}

extern "C" unsigned char data_104181ec[];

extern "C" unsigned char data_10418284[];

extern "C" void fn_030a96a8(void*, int);

extern "C" void fn_030a98a8(void*);

extern "C" void fn_042136f0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_10418284;
        (*(const void**)((char*)object + 24)) = data_104181ec;
        fn_030a98a8(object);
        fn_030a96a8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_042137dc(void* p) { return false; }

extern "C" bool fn_042137e4(void* p) { return false; }

extern "C" bool fn_042137ec(void* p) { return true; }

extern "C" bool fn_042137f4(void* p) { return false; }

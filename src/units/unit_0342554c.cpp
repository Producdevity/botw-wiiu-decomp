#include "botw/heap_manager.h"

namespace {
struct FlagMemberInitTarget {
    char unknown_0[0x20];
    char member_20[0x4D];
    unsigned char flag_6d;
};
} // namespace

extern "C" void fn_030980d4(void*);

extern "C" void fn_03422eb4(void* object) {
    int flag = static_cast<FlagMemberInitTarget*>(object)->flag_6d;
    if (flag == 0) {
        fn_030980d4(static_cast<FlagMemberInitTarget*>(object)->member_20);
        static_cast<FlagMemberInitTarget*>(object)->flag_6d = 1;
    }
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" unsigned char data_102c31cc[];

extern "C" void fn_034241c4(void* self, int flags) {
    unsigned char* vtable = data_102c31cc;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_030bbd6c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_03424224(void* self, int flags) {
    unsigned char* vtable = data_102c31cc;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_030bbd6c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03424b9c(void* storage);

extern "C" const unsigned char data_102c35fc[];

extern "C" void* data_1046f5e8;

extern "C" Disposer* data_1046f5ec;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102c35fc;
    }
};
} // namespace

extern "C" void* fn_03424bec(void* heap) {
    if (data_1046f5e8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x20, heap, 4));
        data_1046f5ec = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03424b9c(instance);
        }
        data_1046f5e8 = instance;
    }
    return data_1046f5e8;
}

extern "C" int fn_034253b4(void* object) {
    return ((*(unsigned short*)(*(char**)((char*)object + 24) + 288)) >> 9) & 1;
}

extern "C" int fn_034253c4(void* object) {
    return ((*(unsigned short*)(*(char**)((char*)object + 24) + 288)) >> 4) & 1;
}

extern "C" int fn_034253ec(void* object) {
    return ((*(unsigned short*)(*(char**)((char*)object + 24) + 288)) >> 11) & 1;
}

extern "C" int fn_03425458() { return 0; }

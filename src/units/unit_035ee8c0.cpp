#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_035ee368(void* storage);

extern "C" const unsigned char data_102f3640[];

extern "C" void* data_1047b014;

extern "C" Disposer* data_1047b018;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102f3640;
    }
};
} // namespace

extern "C" void* fn_035ee404(void* heap) {
    if (data_1047b014 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x24, heap, 4));
        data_1047b018 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_035ee368(instance);
        }
        data_1047b014 = instance;
    }
    return data_1047b014;
}

extern "C" void fn_035ee59c(void* object) {
    int flags = *(int*)((char*)object + 28) & ~6;
    int* slot = (int*)((char*)object + 28);
    *slot = flags;
}

typedef int s32;

extern "C" void fn_035ee4b8(void*, int);

extern "C" void fn_035ee59c(void*);

namespace {
struct FlagsSetTarget {
    char unknown_0[0x18];
    s32 flags;
};
} // namespace

extern "C" void fn_035ee5ac(void* object) {
    fn_035ee4b8(object, 1);
    fn_035ee59c(object);
    static_cast<FlagsSetTarget*>(object)->flags |= 7;
}

#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02e8bd48(void* storage);

extern "C" const unsigned char data_10218cc8[];

extern "C" void* data_104698c8;

extern "C" Disposer* data_104698cc;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10218cc8;
    }
};
} // namespace

extern "C" void* fn_02e8be74(void* heap) {
    if (data_104698c8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x148, heap, 4));
        data_104698cc = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02e8bd48(instance);
        }
        data_104698c8 = instance;
    }
    return data_104698c8;
}

extern "C" void fn_02e8bf94(void* p) { *((unsigned char*)p + 20) = 0; }

extern "C" void fn_02e8c0fc(void*);

extern "C" void fn_02e8c178(void*);

extern "C" void fn_02e8c314(void*);

namespace {
struct FlagsClearTarget {
    char unknown_0[0x14];
    unsigned char flags;
    char value_15;
    char unknown_16[2];
    int value_18;
};
} // namespace

extern "C" void fn_02e8c31c(void* self) {
    unsigned char flags = static_cast<FlagsClearTarget*>(self)->flags & ~2;
    static_cast<FlagsClearTarget*>(self)->value_15 = 0;
    static_cast<FlagsClearTarget*>(self)->flags = flags;
    fn_02e8c314(self);
    fn_02e8c0fc(self);
    fn_02e8c178(self);
    static_cast<FlagsClearTarget*>(self)->value_18 = 0;
}

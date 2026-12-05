#include "botw/heap_manager.h"

extern "C" void* fn_02a3a4f8(void* p) { return (char*)p + 16; }

extern "C" void* fn_02a3a5f0(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02a3a5f8(void* storage);

extern "C" const unsigned char data_10188dc4[];

extern "C" void* data_10463804;

extern "C" Disposer* data_10463808;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10188dc4;
    }
};
} // namespace

extern "C" void* fn_02a3a638(void* heap) {
    if (data_10463804 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x18, heap, 4));
        data_10463808 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02a3a5f8(instance);
        }
        data_10463804 = instance;
    }
    return data_10463804;
}

extern "C" void fn_02a3d0b4(void*, void* q) { *(int*)((char*)q + 0) = 0; }

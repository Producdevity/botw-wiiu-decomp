#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_035f7a94(void* storage);

extern "C" const unsigned char data_102f6b48[];

extern "C" void* data_1047b04c;

extern "C" Disposer* data_1047b050;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102f6b48;
    }
};
} // namespace

extern "C" void* fn_035f7c30(void* heap) {
    if (data_1047b04c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xac, heap, 4));
        data_1047b050 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_035f7a94(instance);
        }
        data_1047b04c = instance;
    }
    return data_1047b04c;
}

extern "C" void fn_035f8cb4(void* self, void* layout);

extern "C" void fn_035f8d48(char* self) { fn_035f8cb4(self, self + 40); }

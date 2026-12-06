#include "botw/heap_manager.h"

extern "C" int fn_02a18e74() { return 1; }

extern "C" void fn_02a18e7c(int a0) {}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02a18fa4(void* storage);

extern "C" const unsigned char data_101877d0[];

extern "C" void* data_10463748;

extern "C" Disposer* data_1046374c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101877d0;
    }
};
} // namespace

extern "C" void* fn_02a19120(void* heap) {
    if (data_10463748 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xad0, heap, 4));
        data_1046374c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02a18fa4(instance);
        }
        data_10463748 = instance;
    }
    return data_10463748;
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" bool fn_0378da88(void*);

extern "C" bool fn_0378dacc(void*, void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02a19bd8(void* object, void* key) {
    void* lock = (char*)object + 2612;
    fn_030bb668(lock);
    void* slot = (char*)object + 2588;
    void* handle = key;
    if (fn_0378da88(slot) && fn_0378dacc(slot, handle)) {
        fn_0378da14(slot);
    }
    fn_030bb69c(lock);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[2684];
    unsigned int value;
};
} // namespace

extern "C" void fn_02a19f30(InferredObject* object) { object->value |= 0x20u; }

extern "C" void fn_037924b4(void*, float);

extern "C" void fn_02a19ff8(char* value, float index) { fn_037924b4((void*)(value + 2728), index); }

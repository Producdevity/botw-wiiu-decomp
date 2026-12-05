#include "botw/heap_manager.h"

extern "C" unsigned fn_03792364(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" void fn_0379236c(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03792578(void* storage);

extern "C" const unsigned char data_10319d4c[];

extern "C" void* data_1047c258;

extern "C" Disposer* data_1047c25c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10319d4c;
    }
};
} // namespace

extern "C" void* fn_03792874(void* heap) {
    if (data_1047c258 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xf0, heap, 4));
        data_1047c25c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03792578(instance);
        }
        data_1047c258 = instance;
    }
    return data_1047c258;
}

extern "C" void fn_03793250(void* p, unsigned v) {
    if (*((unsigned char*)p + 21))
        return;
    *(unsigned*)((char*)p + 24) = v;
    *((unsigned char*)p + 21) = 1;
}

extern "C" void fn_0379326c(void* p) { *((unsigned char*)p + 21) = 0; }

extern "C" unsigned char fn_03793278(void* p) { return *((unsigned char*)p + 21); }

extern "C" unsigned fn_03793280(void* p) { return *(unsigned*)((char*)p + 24); }

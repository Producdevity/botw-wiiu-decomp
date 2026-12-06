#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0378e548(void* storage);

extern "C" const unsigned char data_10319cd0[];

extern "C" void* data_1047c244;

extern "C" Disposer* data_1047c248;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10319cd0;
    }
};
} // namespace

extern "C" void* fn_0378e770(void* heap) {
    if (data_1047c244 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1144, heap, 4));
        data_1047c248 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0378e548(instance);
        }
        data_1047c244 = instance;
    }
    return data_1047c244;
}

extern "C" bool fn_0378f190(const void* self, int bit) {
    unsigned short mask = (unsigned short)(1 << bit);
    return (*(const unsigned short*)((const char*)self + 280) & mask) != 0;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[280];
    unsigned short value;
};
} // namespace

extern "C" void fn_0378f1b0(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned short>(object->value | bits);
}

extern "C" void fn_0378f1d0(void* p) { *((unsigned char*)p + 275) = 0; }

extern "C" void fn_0394931c(void*);

extern "C" void fn_0378fca0(void* object) { fn_0394931c(*(void**)((char*)object + 264)); }

extern "C" void fn_03949674(int);

extern "C" void fn_0378fd38(void* object) { fn_03949674(*(int*)((char*)object + 264)); }

namespace {
struct SaturatingCounterTarget {
    char unknown_0[0x117];
    unsigned char counter;
};
} // namespace

extern "C" void fn_0378fd5c(void* self) {
    SaturatingCounterTarget* object = static_cast<SaturatingCounterTarget*>(self);
    unsigned char counter = object->counter;
    if (counter != 0xFF) {
        object->counter = counter + 1;
    }
}

extern "C" void fn_0378fd74(unsigned char* p) {
    unsigned char v = p[279];
    if (v)
        p[279] = v - 1;
}

extern "C" void fn_03790a3c(void* object, int value) {
    *(int*)(*(char**)((char*)object + 252) + 24136) = 0;
    *(unsigned char*)((char*)object + 21) = value;
}

extern "C" void* data_1047c254;

extern "C" void* data_1047c250;

extern "C" void fn_037922d0() {
    if (data_1047c254) {
        void* p = data_1047c254;
        data_1047c254 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047c250) {
            void* q = data_1047c250;
            (*(void (**)(void*, int))(*(char**)((char*)q + 24) + 12))(q, 3);
        }
        data_1047c250 = 0;
    }
}

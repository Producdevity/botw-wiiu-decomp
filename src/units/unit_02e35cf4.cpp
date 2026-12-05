#include "botw/heap_manager.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02e34ba4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02e34be4(void* storage);

extern "C" const unsigned char data_10213b2c[];

extern "C" void* data_10467c34;

extern "C" Disposer* data_10467c38;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10213b2c;
    }
};
} // namespace

extern "C" void* fn_02e34c40(void* heap) {
    if (data_10467c34 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x20, heap, 4));
        data_10467c38 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02e34be4(instance);
        }
        data_10467c34 = instance;
    }
    return data_10467c34;
}

extern "C" void fn_02e34ce0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e34cf4(unsigned int* output) {
    output[2] = 0u;
    output[0] = 0u;
    output[1] = 0u;
}

typedef signed char s8;

extern "C" void fn_02e2a248(void*, unsigned char);

extern "C" void fn_03070fd8(int);

extern "C" void* data_10467be0;

extern "C" void* data_1047c244;

extern "C" void fn_02e34f4c(void) {
    fn_03070fd8(1);
    fn_02e2a248(data_10467be0, 0U);
    (*(s8*)((char*)(data_1047c244) + (0x113))) = 1;
}

typedef unsigned int u32;

extern "C" void fn_02e34cf4(unsigned int*);

extern "C" void fn_02e34f4c(void);

extern "C" void fn_02e34f90(void);

extern "C" void fn_0307e078(void);

extern "C" void fn_03a122f0(void*, unsigned);

extern "C" void* data_1047e408;

extern "C" u32 data_105296b4;

namespace {
struct Object {
    char padding_0[0x18];
    signed char active;
};
} // namespace

extern "C" void fn_02e350b4(void* object) {
    reinterpret_cast<Object*>(object)->active = 0;
    fn_03a122f0(data_1047e408, 0U);
    fn_02e34f4c();
    fn_02e34f90();
    fn_0307e078();
    fn_02e34cf4(&data_105296b4);
}

namespace {
struct InferredObject {
    unsigned char padding_0[8];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02e351fc(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_02e2a248(void*, unsigned char);

namespace {
struct Global {
    char padding_0[0x113];
    signed char value;
};
} // namespace

extern "C" void fn_02e357b8(int reset) {
    if (reset != 0) {
        fn_03070fd8(0);
    }
    fn_02e2a248(data_10467be0, 1U);
    ((Global*)data_1047c244)->value = 5;
}

extern "C" void fn_02e35b70(void* p, unsigned char v) { *((unsigned char*)p + 27) = v; }

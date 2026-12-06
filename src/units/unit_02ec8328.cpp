#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02ec2c38(void* storage);

extern "C" const unsigned char data_1021c01c[];

extern "C" void* data_10469a30;

extern "C" Disposer* data_10469a34;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1021c01c;
    }
};
} // namespace

extern "C" void* fn_02ec2de8(void* heap) {
    if (data_10469a30 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x138, heap, 4));
        data_10469a34 = new (memory + 8) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02ec2c38(instance);
        }
        data_10469a30 = instance;
    }
    return data_10469a30;
}

extern "C" void fn_02ec2f08() {}

namespace {}

extern "C" bool fn_02ec2f0c(int value) { return value == 7 || value == 8; }

extern "C" bool fn_02ec3848(int value) { return value == 3 || value == 4; }

extern "C" bool fn_02ec4378(int value) { return value == 5 || value == 6 || value == 8; }

extern "C" bool fn_02ec43a0(int value) { return value == 2 || value == 4; }

typedef int s32;

extern "C" void fn_03088a00(void*);

extern "C" void fn_03088a08(void*);

extern "C" void fn_03088a10(int);

extern "C" void fn_03088a18(void*);

extern "C" void fn_03088a30(int);

extern "C" unsigned char data_10549fec[];

namespace {
struct StateCheckTarget {
    char unknown_0[0x18];
    s32 state;
};
} // namespace

extern "C" void fn_02ec5c90(void* object) {
    if (static_cast<StateCheckTarget*>(object)->state != 0xA) {
        fn_03088a00(data_10549fec);
        fn_03088a08(0);
        fn_03088a18(0);
        fn_03088a10(-1);
        fn_03088a30(-1);
    }
}

extern "C" bool fn_02ec7120(int value) { return value == 1 || value == 3 || value == 14; }

extern "C" int fn_035ff2ac(void*);

extern "C" void* data_1047b054;

extern "C" int fn_02ec7f74(void) {
    void* manager = data_1047b054;
    int result = 1;
    if (manager != 0) {
        result = fn_035ff2ac(manager);
        if (result < 1) {
            result = 1;
        }
    }
    return result;
}

extern "C" void fn_0378da14(void*);

extern "C" void fn_02ec8278(int value) { fn_0378da14((void*)(value + 256)); }

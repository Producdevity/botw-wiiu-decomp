#include "botw/heap_manager.h"

extern "C" int fn_02da588c() { return 0; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02da5894(void* storage);

extern "C" const unsigned char data_101e89ec[];

extern "C" void* data_10463f5c;

extern "C" Disposer* data_10463f60;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101e89ec;
    }
};
} // namespace

extern "C" void* fn_02da590c(void* heap) {
    if (data_10463f5c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x18, heap, 4));
        data_10463f60 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02da5894(instance);
        }
        data_10463f5c = instance;
    }
    return data_10463f5c;
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02e18dd4(void*);

extern "C" int fn_02e18e14(void*);

extern "C" u8 fn_02da59dc(void) {
    s32 result;

    result = 0;
    if ((fn_02e18dd4(0) != 0) && (fn_02e18e14(0) == 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_02da5dd0(void* p) { *((unsigned char*)p + 20) = 0; }

extern "C" int fn_02e1a2a0(void*);

extern "C" int fn_02e1a2b0(void*);

extern "C" int fn_02e1a2c0(void*);

extern "C" u8 fn_02da6120(void) {
    s32 result = 0;
    if ((fn_02e1a2a0(0) != 0) && (fn_02e1a2b0(0) == 0) && (fn_02e1a2c0(0) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_02e1ad8c(int);

extern "C" int fn_02e1ad9c(int);

extern "C" int fn_02e1adac(int);

extern "C" int fn_02e1adbc(int);

extern "C" int fn_02e1adcc(int);

extern "C" int fn_02da6180() {
    int level;

    if (fn_02e1adcc(0) != 0) {
        return 5;
    }
    if (fn_02e1adbc(0) != 0) {
        return 4;
    }
    if (fn_02e1adac(0) != 0) {
        return 3;
    }
    level = 2;
    if (fn_02e1ad9c(0) == 0) {
        level = fn_02e1ad8c(0);
    }
    return level;
}

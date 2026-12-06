#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03191988(void* storage);

extern "C" const unsigned char data_1028c040[];

extern "C" void* data_1046cf88;

extern "C" Disposer* data_1046cf8c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1028c040;
    }
};
} // namespace

extern "C" void* fn_031919ec(void* heap) {
    if (data_1046cf88 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1bc, heap, 4));
        data_1046cf8c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03191988(instance);
        }
        data_1046cf88 = instance;
    }
    return data_1046cf88;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0386cf00(void*, int);

namespace {
struct BlockPairDestroyTarget {
    char unknown_0[0x14];
    char block_14[0xD4];
    char block_e8[1];
};
} // namespace

extern "C" void fn_03191a8c(void* object, int flags) {
    if (object != 0) {
        fn_0386cf00(static_cast<BlockPairDestroyTarget*>(object)->block_e8, 2);
        fn_0386cf00(static_cast<BlockPairDestroyTarget*>(object)->block_14, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_0386d1a8(void*, unsigned);

namespace {
struct Values {
    u32 first;
    u32 second;
};
} // namespace

extern "C" s32 fn_03191aec(s32 base, void* values) {
    fn_0386d1a8((void*)(base + 0x14), ((Values*)values)->first);
    fn_0386d1a8((void*)(base + 0xE8), ((Values*)values)->second);
    return 1;
}

extern "C" void fn_03191b3c(int a0) {}

extern "C" void fn_0386d048(int value, int result);

extern "C" void fn_03191b60(int value, int index) { fn_0386d048(value + 20, index); }

extern "C" void fn_03191b68(int value, int index) { fn_0386d048(value + 232, index); }

extern "C" unsigned fn_03191b88(void* p) { return *(unsigned*)((char*)p + 24); }

extern "C" void fn_0386cf60(void* object);

extern "C" void fn_03191b90(void* object) { fn_0386cf60((char*)object + 20); }

extern "C" void fn_03191b98(void* object) { fn_0386cf60((char*)object + 232); }

extern "C" int fn_03191b70(void*);

extern "C" void* data_1046cf88;

extern "C" const unsigned char data_10549dd0[];

namespace {
struct Vec3 {
    float x;
    float y;
    float z;
};
struct Source {
    char unknown_0[0x34];
    Vec3 value;
};
} // namespace

extern "C" int fn_03191eb0(void* result) {
    int found = fn_03191b70(data_1046cf88);
    if (found == 0) {
        ((Vec3*)result)->x = ((const Vec3*)data_10549dd0)->x;
        ((Vec3*)result)->y = ((const Vec3*)data_10549dd0)->y;
        ((Vec3*)result)->z = ((const Vec3*)data_10549dd0)->z;
        return 0;
    }
    ((Vec3*)result)->x = ((Source*)found)->value.x;
    ((Vec3*)result)->y = ((Source*)found)->value.y;
    ((Vec3*)result)->z = ((Source*)found)->value.z;
    return 1;
}

typedef float f32;

extern "C" int fn_03191b70(void*);

extern "C" f32 data_1028c09c;

extern "C" void* data_1046cf88;

namespace {
struct Entry {
    unsigned char unknown_0[0x68];
    f32 value;
};
} // namespace

extern "C" f32 fn_03192110(void) {
    s32 entry;

    entry = fn_03191b70(data_1046cf88);
    if (entry == 0) {
        return data_1028c09c;
    }
    return ((Entry*)entry)->value;
}

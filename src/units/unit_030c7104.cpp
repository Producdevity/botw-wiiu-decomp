#include "botw/heap_manager.h"
#include "botw/teardown.h"

extern "C" const float data_1027b77c;

extern "C" float fn_030c3ecc(void* p) { return data_1027b77c; }

extern "C" const float data_1027b780;

extern "C" float fn_030c3ed8(void* p) { return data_1027b780; }

extern "C" int fn_030c3ee4(void* p) { return 128; }

static inline unsigned advance_seed(unsigned value, unsigned index) {
    return 1812433253u * (value ^ (value >> 30)) + index;
}

extern "C" void fn_030c48dc(unsigned* state, unsigned seed) {
    state[0] = advance_seed(seed, 1);
    state[1] = advance_seed(state[0], 2);
    state[2] = advance_seed(state[1], 3);
    state[3] = advance_seed(state[2], 4);
}

extern "C" unsigned fn_030c499c(unsigned* state) {
    const unsigned temporary = state[0] ^ (state[0] << 11);
    state[0] = state[1];
    state[1] = state[2];
    state[2] = state[3];
    state[3] = (state[3] ^ (state[3] >> 19)) ^ (temporary ^ (temporary >> 8));
    return state[3];
}

extern "C" const unsigned* fn_030c49e0(const unsigned* state, unsigned* first, unsigned* second,
                                       unsigned* third, unsigned* fourth) {
    *first = state[0];
    *second = state[1];
    *third = state[2];
    *fourth = state[3];
    return state;
}

struct Crc32Context {
    unsigned int hash;
};

extern "C" unsigned int fn_030c5cc0(Crc32Context* context, const char* text);

extern "C" unsigned int fn_030c5d30(const char* text) {
    Crc32Context context;
    context.hash = 0xffffffff;
    return fn_030c5cc0(&context, text);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_030c5d60(void* storage);

extern "C" const unsigned char data_1027b8ac[];

extern "C" void* data_1046c954;

extern "C" Disposer* data_1046c958;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1027b8ac;
    }
};
} // namespace

extern "C" void* fn_030c5e30(void* heap) {
    if (data_1046c954 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x3c, heap, 4));
        data_1046c958 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_030c5d60(instance);
        }
        data_1046c954 = instance;
    }
    return data_1046c954;
}

extern "C" void fn_030c6580(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_1027b954;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_030c65a0(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_1027b954;
    }
}

extern "C" void fn_030c65e8(void* p, unsigned v) { *(unsigned*)((char*)p + 0) = v; }

extern "C" void fn_030c66c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef unsigned char u8;

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" int fn_030c66dc(void*, void*, void*, void*, void*);

extern "C" void fn_030c77d0(void*);

extern "C" void fn_03c1942c(void*);

extern "C" unsigned char fn_03c2dabc(void);

namespace {
struct LockedMemberCallTarget {
    char unknown_0[4];
    char member[0x178];
    void* handler;
    char unknown_180[4];
    char lock[0x3C];
    u8 locked;
};
} // namespace

extern "C" void fn_030c6c88(void* object, void* first, void* second, void* third, void* fourth) {
    if ((fn_030c66dc(object, first, second, third, fourth) != 0) && (fn_03c2dabc() != 0)) {
        if (static_cast<s32>(static_cast<LockedMemberCallTarget*>(object)->locked) != 0) {
            void* lock = static_cast<LockedMemberCallTarget*>(object)->lock;
            fn_030bb668(lock);
            fn_03c1942c(static_cast<LockedMemberCallTarget*>(object)->member);
            fn_030bb69c(lock);
        } else {
            fn_03c1942c(static_cast<LockedMemberCallTarget*>(object)->member);
        }
        if (static_cast<LockedMemberCallTarget*>(object)->handler != 0) {
            fn_030c77d0(static_cast<LockedMemberCallTarget*>(object)->handler);
        }
    }
}

#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02e8968c(void* storage);

extern "C" const unsigned char data_10218810[];

extern "C" void* data_1046989c;

extern "C" Disposer* data_104698a0;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10218810;
    }
};
} // namespace

extern "C" void* fn_02e897bc(void* heap) {
    if (data_1046989c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x60, heap, 4));
        data_104698a0 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02e8968c(instance);
        }
        data_1046989c = instance;
    }
    return data_1046989c;
}

extern "C" void fn_02e899b0(int);

extern "C" void fn_02e899c4(int value) { fn_02e899b0(value); }

struct State {
    char unknown_0[79];
    unsigned char flags;
};

extern "C" void fn_02e8aa38(State* self, bool first, bool second, bool alternate) {
    if (alternate) {
        if (first)
            self->flags |= 4;
        else
            self->flags &= ~4;
        if (second)
            self->flags |= 8;
        else
            self->flags = __RLWINM(self->flags, 0, 29, 27);
    } else {
        if (first)
            self->flags |= 1;
        else
            self->flags &= ~1;
        if (second)
            self->flags |= 2;
        else
            self->flags = __RLWINM(self->flags, 0, 31, 29);
    }
}

typedef signed char s8;

typedef int s32;

extern "C" int fn_02e89a1c(void*);

extern "C" int fn_02e89ab4(void*);

extern "C" int fn_02e89b4c(void*);

namespace {
struct ComputedValuesTarget {
    char unknown_0[0x18];
    s32 value_18;
    s32 value_1c;
    s32 value_20;
    char unknown_24[0x29];
    s8 flag;
};
} // namespace

extern "C" void fn_02e8b630(void* object) {
    static_cast<ComputedValuesTarget*>(object)->value_18 = fn_02e89a1c(object);
    static_cast<ComputedValuesTarget*>(object)->value_1c = fn_02e89ab4(object);
    static_cast<ComputedValuesTarget*>(object)->value_20 = fn_02e89b4c(object);
    static_cast<ComputedValuesTarget*>(object)->flag = 0;
}

namespace {
struct Stream {
    unsigned char unknown_0[56];
    int position;
};
} // namespace

extern "C" int fn_02e8b72c(void* stream, int requested) {
    int position;
    unsigned int capacity;

    if (requested != 0) {
        capacity = fn_02e89ab4(stream);
        position = ((Stream*)stream)->position;
        if ((unsigned int)(position + requested) > capacity) {
            return capacity - position;
        }
    }
    return requested;
}

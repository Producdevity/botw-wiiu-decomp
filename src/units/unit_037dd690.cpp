#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"

struct Opaque_037d97e4;

extern "C" {
extern Opaque_037d97e4* data_1047c35c;
}

extern "C" Opaque_037d97e4* fn_037d97e4(void) { return data_1047c35c; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_030cb670(void*);

extern "C" s32 data_1031e048;

extern "C" s32** fn_037d9990(s32** object) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(0x78U)), ((result == 0) == 0))) {
        fn_030cb670(result);
        *result = &data_1031e048;
    }
    return result;
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" int** fn_037d9990(int** storage);

extern "C" const unsigned char data_1031e038[];

extern "C" void* data_1047c370;

extern "C" Disposer* data_1047c374;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1031e038;
    }
};
} // namespace

extern "C" void* fn_037d99e4(void* heap) {
    if (data_1047c370 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x78, heap, 8));
        data_1047c374 = new (memory + 104) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_037d9990(static_cast<int**>(instance));
        }
        data_1047c370 = instance;
    }
    return data_1047c370;
}

extern "C" void* data_1047c38c;

extern "C" void* data_1047c388;

extern "C" void fn_037da6f4() {
    if (data_1047c38c) {
        void* p = data_1047c38c;
        data_1047c38c = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047c388) {
            void* q = data_1047c388;
            (*(void (**)(void*, int))(*(char**)((char*)q + 28) + 12))(q, 3);
        }
        data_1047c388 = 0;
    }
}

extern "C" void* data_1047c39c;

extern "C" void* data_1047c398;

extern "C" void fn_037daeec() {
    if (data_1047c39c) {
        void* p = data_1047c39c;
        data_1047c39c = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047c398) {
            void* q = data_1047c398;
            (*(void (**)(void*, int))(*(char**)q + 12))(q, 3);
        }
        data_1047c398 = 0;
    }
}

extern "C" void fn_03513128(int);

extern "C" void fn_0355ec60(int);

extern "C" void fn_03573a9c(int);

extern "C" void fn_03586d90(int);

extern "C" void fn_03589e68(int);

namespace {
struct StateFlagsTarget {
    char unknown_0[0x18];
    int value_18;
    int value_1c;
    char unknown_20[8];
    int value_28;
    char unknown_2c[0x1C];
    int value_48;
    int value_4c;
    char unknown_50[0x24];
    int state;
    char unknown_78[0xD4];
    unsigned char flags;
};
} // namespace

extern "C" void fn_037dcce4(void* object) {
    StateFlagsTarget* self = reinterpret_cast<StateFlagsTarget*>(object);
    fn_03589e68(self->value_28);
    fn_03513128(self->value_18);
    fn_0355ec60(self->value_1c);
    fn_03586d90(self->value_48);
    fn_03573a9c(self->value_4c);
    self->state = 2;
    self->flags |= 4;
}

extern "C" void fn_0355ef3c(void*);

extern "C" void fn_0359a918(void*);

namespace {
struct Owner {
    char unknown_0[0x1C];
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_037dce28(void* object) {
    Owner* owner = (Owner*)object;

    if (owner->first != 0) {
        fn_0355ef3c(owner->first);
    }
    if (owner->second != 0) {
        fn_0359a918(owner->second);
    }
}

namespace {
struct InferredInner {
    unsigned char unknown_0[4];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[44];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_037dd490(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_0351380c(void*);

namespace {
struct Counter {
    char unknown_0[0x24];
    int count;
};

struct Holder {
    char unknown_0[0x14];
    bool active;
    char unknown_15[3];
    void* source;
    char unknown_1c[0x1C];
    Counter* counter;
};
} // namespace

extern "C" void fn_037dd508(Holder* self) {
    if (self->active) {
        fn_0351380c(self->source);
        self->counter->count++;
    }
}

extern "C" void fn_037dd9f4() {}

extern "C" const float data_1031e24c;

extern "C" float fn_037dd9f8(void* p) { return data_1031e24c; }

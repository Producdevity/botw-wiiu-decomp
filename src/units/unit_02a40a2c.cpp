#include "botw/ghs_intrinsics.h"

extern "C" void* data_10463834;

extern "C" void* data_10463830;

extern "C" void fn_02a3ee2c() {
    if (data_10463834) {
        void* p = data_10463834;
        data_10463834 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_10463830) {
            void* q = data_10463830;
            (*(void (**)(void*, int))(*(char**)q + 12))(q, 3);
        }
        data_10463830 = 0;
    }
}

typedef unsigned char u8;

typedef int s32;

extern "C" bool fn_0378da88(void*);

namespace {
struct Object {
    char padding_0[0x14];
    char member[0x2C];
    s32 state;
};
} // namespace

extern "C" u8 fn_02a3ff00(void* object) {
    Object* self = (Object*)object;
    s32 result = 0;

    if (self->state != 1 && fn_0378da88(self->member) != 0) {
        result = 1;
    }
    return result;
}

namespace {
struct Node {
    unsigned char padding_0[0x14];
    unsigned char list[0x2C];
    int state;
};
} // namespace

extern "C" bool fn_0378da88(void*);

extern "C" unsigned char fn_02a3ff4c(void* object) {
    Node* node = (Node*)object;
    int result = 0;
    if (node->state != 1 && fn_0378da88(node->list) == 0) {
        result = 1;
    }
    return result;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a414e4(void* storage) {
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

#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02e2b704(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02e2b730(void* storage) {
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

extern "C" void* data_10467bec;

extern "C" void* data_10467be8;

extern "C" void fn_02e2b8dc() {
    if (data_10467bec) {
        void* p = data_10467bec;
        data_10467bec = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_10467be8) {
            void* q = data_10467be8;
            (*(void (**)(void*, int))(*(char**)((char*)q + 48) + 12))(q, 3);
        }
        data_10467be8 = 0;
    }
}

namespace {
struct Object {
    unsigned char padding_0[40];
    int state;
};
} // namespace

extern "C" void fn_02e2c9dc(Object* object, int value) {
    if (object->state == 0)
        object->state = value;
}

extern "C" unsigned fn_02e2c9f0(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" void fn_02e321ac(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 40);
    if (target != 0) {
        target[2105] = 1;
    }
}

extern "C" void fn_02e32b0c(int a0) {}

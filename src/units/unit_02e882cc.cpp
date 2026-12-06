#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_10218724;

namespace {
struct Object {
    int value;
    int* table;
};
} // namespace

extern "C" void fn_02e86260(void* storage) {
    Object* object = (Object*)storage;

    if (object != 0 || (object = (Object*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->table = &data_10218724;
    }
}

extern "C" void fn_02e862a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_02e867e4(unsigned* destination, unsigned value) { *destination = value; }

extern "C" int fn_02e867ec(int value) {
    if (value == 0)
        return 2;
    if (value == 1)
        return 3;
    return value == 2 ? 4 : -1;
}

extern "C" bool fn_02e86820(const unsigned* value) {
    for (unsigned mode = 2; mode < 5; ++mode)
        if (*value == mode)
            return true;
    return false;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[64];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02e86850(const InferredObject* object) { return object->value != 0; }

namespace {
struct Block {
    int a;
    int b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    unsigned char flag;
    char unknown_21[3];
    int tail;
};

struct Dest {
    char unknown_0[0x1C];
    Block data;
};
} // namespace

extern "C" void fn_02e86904(void* dest, void* source) {
    ((Dest*)dest)->data.a = ((Block*)source)->a;
    ((Dest*)dest)->data.b = ((Block*)source)->b;
    ((Dest*)dest)->data.c = ((Block*)source)->c;
    ((Dest*)dest)->data.d = ((Block*)source)->d;
    ((Dest*)dest)->data.e = ((Block*)source)->e;
    ((Dest*)dest)->data.f = ((Block*)source)->f;
    ((Dest*)dest)->data.g = ((Block*)source)->g;
    ((Dest*)dest)->data.h = ((Block*)source)->h;
    ((Dest*)dest)->data.flag = ((Block*)source)->flag;
    ((Dest*)dest)->data.tail = ((Block*)source)->tail;
}

extern "C" void* data_1046987c;

extern "C" char* data_10469878;

extern "C" void fn_02e86dcc() {
    if (data_1046987c) {
        void* p = data_1046987c;
        data_1046987c = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_10469878) {
            void* q = (void*)data_10469878;
            (*(void (**)(void*, int))(*(char**)((char*)q + 2908) + 12))(q, 3);
        }
        data_10469878 = 0;
    }
}

extern "C" void fn_02e8818c(void* p, float v) { *(float*)((char*)p + 2880) = v; }

extern "C" float fn_02e88194(void* p) { return *(float*)((char*)p + 2880); }

extern "C" unsigned char fn_02e88214(void* p) { return *((unsigned char*)p + 2884); }

extern "C" void fn_02e8821c(void* p, unsigned char v) { *((unsigned char*)p + 2884) = v; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02e88c94(void* storage) {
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

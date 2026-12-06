#include "botw/teardown.h"
#include "botw/proc_accessor.h"

extern "C" void fn_030ff64c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_030ff660(void* storage) {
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

extern "C" int fn_030ff844() { return 1; }

extern "C" int fn_030ff894() { return 1; }

namespace {
struct Vtable {
    char unknown_0[0x4C];
    void (*method_4C)(void*);
};

struct Object {
    char unknown_0[7];
    unsigned char state;
    char unknown_8[4];
    int value_c;
    Vtable* vtable;
};
} // namespace

extern "C" int fn_030ffaf0(void* self) {
    if (((Object*)self)->state == 2) {
        ((Object*)self)->vtable->method_4C(self);
        ((Object*)self)->state = 0;
    }
    Object* object = (Object*)self;
    return object->value_c;
}

extern "C" unsigned data_1054b02c;

extern "C" float data_1054b030;

extern "C" float data_1054b034;

extern "C" unsigned data_1054b038;

extern "C" const float data_1027eb44;

extern "C" const float data_1027eb48;

extern "C" void fn_030ffd50() {
    data_1054b02c = 0;
    data_1054b030 = data_1027eb44;
    data_1054b034 = data_1027eb48;
    data_1054b038 = 0x8004efu;
}

extern "C" void fn_030ffe88(ProcAccessor* accessor);

extern "C" void fn_03100004(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_030ffe88(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

extern "C" int fn_03100054(const unsigned* a, const unsigned* b) {
    if (*a < *b)
        return -1;
    return *a > *b;
}

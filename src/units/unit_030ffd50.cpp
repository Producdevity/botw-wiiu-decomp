#include "botw/teardown.h"
#include "botw/proc_accessor.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_030ff64c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_030ff660(void* storage) { return zeroed_pair::construct(storage); }

extern "C" int fn_030ff844() { return 1; }

extern "C" int fn_030ff894() { return 1; }

namespace {
struct Vtable {
    char unknown_0[0x4C];
    void (*method_4C)(void*);
};

struct StateVtableTarget {
    char unknown_0[7];
    unsigned char state;
    char unknown_8[4];
    int value_c;
    Vtable* vtable;
};
} // namespace

extern "C" int fn_030ffaf0(void* self) {
    if (static_cast<StateVtableTarget*>(self)->state == 2) {
        static_cast<StateVtableTarget*>(self)->vtable->method_4C(self);
        static_cast<StateVtableTarget*>(self)->state = 0;
    }
    StateVtableTarget* object = static_cast<StateVtableTarget*>(self);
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

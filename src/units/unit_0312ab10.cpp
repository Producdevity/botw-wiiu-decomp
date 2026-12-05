#include "botw/teardown.h"
#include "botw/proc_accessor.h"

extern "C" void fn_0312a6d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct ProcHolder {
    void* vtable;
    void* proc;
};

extern "C" bool fn_0312a6e4(const ProcHolder* holder, ProcAccessor* accessor) {
    void* proc = holder->proc;
    return fn_031f9dc0(accessor, proc);
}

extern "C" int fn_0312aa2c(void* object) { return (*(int*)((char*)object + 4)) + 4; }

extern "C" unsigned data_1054b2ec;

extern "C" float data_1054b2f0;

extern "C" float data_1054b2f4;

extern "C" unsigned data_1054b2f8;

extern "C" const float data_10284450;

extern "C" const float data_10284454;

extern "C" void fn_0312ab10() {
    data_1054b2ec = 0;
    data_1054b2f0 = data_10284450;
    data_1054b2f4 = data_10284454;
    data_1054b2f8 = 0x8004efu;
}

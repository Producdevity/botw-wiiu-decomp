#include "botw/teardown.h"

extern "C" void* fn_03b946bc(void* p) { return (char*)p + 20; }

extern "C" void* fn_03b946c4(void* p) { return (char*)p + 20; }

extern "C" int data_1047f028;

extern "C" int fn_03b946cc() { return data_1047f028; }

extern "C" void fn_03b946d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

#include "botw/teardown.h"

extern "C" void* fn_03b87274(void* p) { return (char*)p + 24; }

extern "C" void* fn_03b8727c(void* p) { return (char*)p + 24; }

extern "C" int data_1047f018;

extern "C" int fn_03b87284() { return data_1047f018; }

extern "C" void fn_03b87290(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

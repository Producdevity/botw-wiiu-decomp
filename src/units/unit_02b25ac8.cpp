#include "botw/teardown.h"

extern "C" void fn_02b257f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b2580c(void* object, void* other) {
    *(float*)object = *(float*)((char*)other + 1144);
}

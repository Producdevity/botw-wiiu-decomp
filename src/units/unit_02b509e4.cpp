#include "botw/teardown.h"

extern "C" void fn_02b4ec78(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b4ed8c(int);

extern "C" void fn_02b4edf4(int value) { fn_02b4ed8c(value); }

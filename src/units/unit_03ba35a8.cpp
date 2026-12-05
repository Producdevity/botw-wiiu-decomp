#include "botw/teardown.h"

extern "C" void fn_03ba32f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ba3634(void* object, unsigned flags);

extern "C" void fn_03ba3304(void* object, unsigned flags) {
    teardown::destroy<fn_03ba3634, 0, 0>(object, flags);
}

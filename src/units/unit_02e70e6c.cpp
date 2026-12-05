#include "botw/teardown.h"

extern "C" void fn_02e70054(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e70148(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

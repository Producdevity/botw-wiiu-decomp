#include "botw/teardown.h"

extern "C" int fn_02b31cb0(int value) {
    if (value == 2)
        return 28;
    return value == 1 ? 27 : 26;
}

extern "C" void fn_02b32388(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

#include "botw/teardown.h"

extern "C" void fn_02492ed0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_02493444(int, int value) { return value / 9; }

extern "C" int fn_02493460(int, int value) { return value / 9; }

#include "botw/teardown.h"

extern "C" void fn_02492588(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_02492c24(int, int value) { return value * 2 / 13; }

extern "C" int fn_02492c44(int, int value) { return value * 2 / 13; }

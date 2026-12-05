#include "botw/teardown.h"

extern "C" int fn_02493fec(int value, int index) { return index; }

extern "C" int fn_02493ff4(int value, int index) { return index; }

extern "C" void fn_0249403c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

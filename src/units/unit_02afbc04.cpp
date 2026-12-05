#include "botw/teardown.h"

extern "C" void fn_02afb258(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10508ee0;

extern "C" float data_10508ee4;

extern "C" float data_10508ee8;

extern "C" unsigned data_10508eec;

extern "C" const float data_101a9a34;

extern "C" const float data_101a9a38;

extern "C" void fn_02afbc04() {
    data_10508ee0 = 0;
    data_10508ee4 = data_101a9a34;
    data_10508ee8 = data_101a9a38;
    data_10508eec = 0x8004efu;
}

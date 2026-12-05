#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_038597a4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_038599b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

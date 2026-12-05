#include "botw/teardown.h"

extern "C" bool fn_0334a834(void* p) { return false; }

extern "C" bool fn_0334a83c(void* p) { return false; }

extern "C" bool fn_0334a848(void* p) { return true; }

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void* fn_0334a854(void*, int);

extern "C" void fn_0334af84(void*, void*);

extern "C" void* fn_0334b1fc(int id, void* heap) {
    void* object = fn_0308e5a0(0x1D0U, heap, 4);

    if (object != 0) {
        object = fn_0334a854(object, id);
    }
    fn_0334af84(object, heap);
    return object;
}

extern "C" void fn_033501f0() {}

extern "C" void fn_033504a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

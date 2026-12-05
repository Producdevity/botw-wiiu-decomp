#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa2790(void* p) { return false; }

extern "C" bool fn_02aa2798(void* p) { return false; }

extern "C" bool fn_02aa27a0(void* p) { return true; }

extern "C" bool fn_02aa27a8(void* p) { return true; }

extern "C" void* fn_02aa27b4(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019fca4[];

extern "C" void* fn_02aa27f4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019fca4>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa2858(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

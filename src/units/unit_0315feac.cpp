#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_0315fd7c(void* p) { return false; }

extern "C" bool fn_0315fd84(void* p) { return false; }

extern "C" bool fn_0315fd8c(void* p) { return true; }

extern "C" bool fn_0315fd94(void* p) { return true; }

extern "C" void* fn_0315fda0(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10288e24[];

extern "C" void* fn_0315fde0(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10288e24>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0315fe44(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

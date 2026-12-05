#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a6d2e8(void* p) { return false; }

extern "C" bool fn_02a6d2f0(void* p) { return false; }

extern "C" bool fn_02a6d2f8(void* p) { return true; }

extern "C" bool fn_02a6d300(void* p) { return true; }

extern "C" void* fn_02a6d30c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10192fac[];

extern "C" void* fn_02a6d34c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10192fac>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a6d3b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

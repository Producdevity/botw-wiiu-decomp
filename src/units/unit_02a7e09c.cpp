#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a7dc40(void* p) { return false; }

extern "C" bool fn_02a7dc48(void* p) { return false; }

extern "C" bool fn_02a7dc50(void* p) { return true; }

extern "C" bool fn_02a7dc58(void* p) { return true; }

extern "C" void* fn_02a7dc64(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10196d18[];

extern "C" void* fn_02a7dca4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10196d18>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7dd08(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

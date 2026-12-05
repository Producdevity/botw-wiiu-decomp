#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a6e9d4(void* p) { return false; }

extern "C" bool fn_02a6e9dc(void* p) { return false; }

extern "C" bool fn_02a6e9e4(void* p) { return true; }

extern "C" bool fn_02a6e9ec(void* p) { return true; }

extern "C" void* fn_02a6e9f8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101934bc[];

extern "C" void* fn_02a6ea38(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_101934bc>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a6ea9c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

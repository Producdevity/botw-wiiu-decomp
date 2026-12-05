#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a801d4(void* p) { return false; }

extern "C" bool fn_02a801dc(void* p) { return false; }

extern "C" bool fn_02a801e4(void* p) { return true; }

extern "C" bool fn_02a801ec(void* p) { return true; }

extern "C" void* fn_02a801f8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101976ec[];

extern "C" void* fn_02a80238(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_101976ec>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a8029c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa8a98(void* p) { return false; }

extern "C" bool fn_02aa8aa0(void* p) { return false; }

extern "C" bool fn_02aa8aa8(void* p) { return true; }

extern "C" bool fn_02aa8ab0(void* p) { return true; }

extern "C" void* fn_02aa8abc(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101a16e0[];

extern "C" void* fn_02aa8afc(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_101a16e0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa8b60(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

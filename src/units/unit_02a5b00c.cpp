#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a5aba4(void* p) { return false; }

extern "C" bool fn_02a5abac(void* p) { return false; }

extern "C" bool fn_02a5abb4(void* p) { return true; }

extern "C" bool fn_02a5abbc(void* p) { return true; }

extern "C" void* fn_02a5abc8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1018ec48[];

extern "C" void* fn_02a5ac08(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1018ec48>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a5ac6c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a99d78(void* p) { return false; }

extern "C" bool fn_02a99d80(void* p) { return false; }

extern "C" bool fn_02a99d88(void* p) { return true; }

extern "C" bool fn_02a99d90(void* p) { return true; }

extern "C" void* fn_02a99d9c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019d984[];

extern "C" void* fn_02a99ddc(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019d984>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a99e40(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

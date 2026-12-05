#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a4c618(void* p) { return false; }

extern "C" bool fn_02a4c620(void* p) { return false; }

extern "C" bool fn_02a4c628(void* p) { return true; }

extern "C" bool fn_02a4c630(void* p) { return true; }

extern "C" void* fn_02a4c63c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1018b7e0[];

extern "C" void* fn_02a4c67c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1018b7e0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a4c6e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

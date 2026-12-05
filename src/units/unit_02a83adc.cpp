#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a83948(void* p) { return false; }

extern "C" bool fn_02a83950(void* p) { return false; }

extern "C" bool fn_02a83958(void* p) { return true; }

extern "C" bool fn_02a83960(void* p) { return true; }

extern "C" void* fn_02a8396c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101983b4[];

extern "C" void* fn_02a839ac(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_101983b4>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a83a10(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

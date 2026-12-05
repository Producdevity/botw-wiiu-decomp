#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a97950(void* p) { return false; }

extern "C" bool fn_02a97958(void* p) { return false; }

extern "C" bool fn_02a97960(void* p) { return true; }

extern "C" bool fn_02a97968(void* p) { return true; }

extern "C" void* fn_02a97974(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019d19c[];

extern "C" void* fn_02a979b4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019d19c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a97a18(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

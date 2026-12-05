#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a79a48(void* p) { return false; }

extern "C" bool fn_02a79a50(void* p) { return false; }

extern "C" bool fn_02a79a58(void* p) { return true; }

extern "C" bool fn_02a79a60(void* p) { return true; }

extern "C" void* fn_02a79a6c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10195d30[];

extern "C" void* fn_02a79aac(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10195d30>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a79b10(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a9c494(void* p) { return false; }

extern "C" bool fn_02a9c49c(void* p) { return false; }

extern "C" bool fn_02a9c4a4(void* p) { return true; }

extern "C" bool fn_02a9c4ac(void* p) { return true; }

extern "C" void* fn_02a9c4b8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019e41c[];

extern "C" void* fn_02a9c4f8(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019e41c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a9c55c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

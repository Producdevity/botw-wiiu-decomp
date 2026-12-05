#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a6f524(void* p) { return false; }

extern "C" bool fn_02a6f52c(void* p) { return false; }

extern "C" bool fn_02a6f534(void* p) { return true; }

extern "C" bool fn_02a6f53c(void* p) { return true; }

extern "C" void* fn_02a6f548(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10193548[];

extern "C" void* fn_02a6f588(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10193548>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a6f5ec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

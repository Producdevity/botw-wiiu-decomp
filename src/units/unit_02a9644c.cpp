#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a962d0(void* p) { return false; }

extern "C" bool fn_02a962d8(void* p) { return false; }

extern "C" bool fn_02a962e0(void* p) { return true; }

extern "C" bool fn_02a962e8(void* p) { return true; }

extern "C" void* fn_02a962f4(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019ccac[];

extern "C" void* fn_02a96334(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019ccac>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a96398(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

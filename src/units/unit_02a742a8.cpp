#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a74150(void* p) { return false; }

extern "C" bool fn_02a74158(void* p) { return false; }

extern "C" bool fn_02a74160(void* p) { return true; }

extern "C" bool fn_02a74168(void* p) { return true; }

extern "C" void* fn_02a74174(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019453c[];

extern "C" void* fn_02a741b4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019453c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a74218(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

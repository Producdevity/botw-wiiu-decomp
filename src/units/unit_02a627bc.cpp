#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a626a0(void* p) { return false; }

extern "C" bool fn_02a626a8(void* p) { return false; }

extern "C" bool fn_02a626b0(void* p) { return true; }

extern "C" bool fn_02a626b8(void* p) { return true; }

extern "C" void* fn_02a626c4(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10190764[];

extern "C" void* fn_02a62704(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10190764>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a62768(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

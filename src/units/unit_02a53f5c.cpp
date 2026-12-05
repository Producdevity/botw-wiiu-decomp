#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a53d54(void* p) { return false; }

extern "C" bool fn_02a53d5c(void* p) { return false; }

extern "C" bool fn_02a53d64(void* p) { return true; }

extern "C" bool fn_02a53d6c(void* p) { return true; }

extern "C" void* fn_02a53d78(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1018d2f0[];

extern "C" void* fn_02a53db8(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1018d2f0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a53e1c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

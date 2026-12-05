#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a41da8(void* p) { return false; }

extern "C" bool fn_02a41db0(void* p) { return false; }

extern "C" bool fn_02a41db8(void* p) { return true; }

extern "C" bool fn_02a41dc0(void* p) { return true; }

extern "C" void* fn_02a41dcc(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10189ac0[];

extern "C" void* fn_02a41e0c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10189ac0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a41e70(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a720c4(void* p) { return false; }

extern "C" bool fn_02a720cc(void* p) { return false; }

extern "C" bool fn_02a720d4(void* p) { return true; }

extern "C" bool fn_02a720dc(void* p) { return true; }

extern "C" void* fn_02a720e8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10193db4[];

extern "C" void* fn_02a72128(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10193db4>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7218c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a7b4ec(void* p) { return false; }

extern "C" bool fn_02a7b4f4(void* p) { return false; }

extern "C" bool fn_02a7b4fc(void* p) { return true; }

extern "C" bool fn_02a7b504(void* p) { return true; }

extern "C" void* fn_02a7b510(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101962e0[];

extern "C" void* fn_02a7b550(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_101962e0>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7b5b4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

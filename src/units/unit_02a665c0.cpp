#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a66408(void* p) { return false; }

extern "C" bool fn_02a66410(void* p) { return false; }

extern "C" bool fn_02a66418(void* p) { return true; }

extern "C" bool fn_02a66420(void* p) { return true; }

extern "C" void* fn_02a6642c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10191610[];

extern "C" void* fn_02a6646c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10191610>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a664d0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

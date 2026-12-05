#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a959e8(void* p) { return false; }

extern "C" bool fn_02a959f0(void* p) { return false; }

extern "C" bool fn_02a959f8(void* p) { return true; }

extern "C" bool fn_02a95a00(void* p) { return true; }

extern "C" void* fn_02a95a0c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019ca34[];

extern "C" void* fn_02a95a4c(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019ca34>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a95ab0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

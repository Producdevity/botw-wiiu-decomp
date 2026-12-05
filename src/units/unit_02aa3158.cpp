#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa303c(void* p) { return false; }

extern "C" bool fn_02aa3044(void* p) { return false; }

extern "C" bool fn_02aa304c(void* p) { return true; }

extern "C" bool fn_02aa3054(void* p) { return true; }

extern "C" void* fn_02aa3060(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019ff10[];

extern "C" void* fn_02aa30a0(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1019ff10>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa3104(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

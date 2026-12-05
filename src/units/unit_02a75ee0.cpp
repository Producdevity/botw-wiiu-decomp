#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a75d10(void* p) { return false; }

extern "C" bool fn_02a75d18(void* p) { return false; }

extern "C" bool fn_02a75d20(void* p) { return true; }

extern "C" bool fn_02a75d28(void* p) { return true; }

extern "C" void* fn_02a75d34(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10194d74[];

extern "C" void* fn_02a75d74(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10194d74>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a75dd8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

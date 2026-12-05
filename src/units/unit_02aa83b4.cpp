#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa8240(void* p) { return false; }

extern "C" bool fn_02aa8248(void* p) { return false; }

extern "C" bool fn_02aa8250(void* p) { return true; }

extern "C" bool fn_02aa8258(void* p) { return true; }

extern "C" void* fn_02aa8264(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101a147c[];

extern "C" void* fn_02aa82a4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_101a147c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa8308(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

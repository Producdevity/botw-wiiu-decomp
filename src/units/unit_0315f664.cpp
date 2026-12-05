#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_0315f534(void* p) { return false; }

extern "C" bool fn_0315f53c(void* p) { return false; }

extern "C" bool fn_0315f544(void* p) { return true; }

extern "C" bool fn_0315f54c(void* p) { return true; }

extern "C" void* fn_0315f558(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10288bb8[];

extern "C" void* fn_0315f598(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_10288bb8>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0315f5fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

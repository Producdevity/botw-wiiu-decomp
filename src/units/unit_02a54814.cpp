#include "botw/teardown.h"
#include "botw/vtable_construction.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a54640(void* p) { return false; }

extern "C" bool fn_02a54648(void* p) { return false; }

extern "C" bool fn_02a54650(void* p) { return true; }

extern "C" bool fn_02a54658(void* p) { return true; }

extern "C" void* fn_02a54664(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1018d578[];

extern "C" void* fn_02a546a4(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0314b124, 16, data_1018d578>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a54708(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c7c0e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c7c134(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02c7c13c(void*) {}

extern "C" void* fn_02c7c140(void* storage) { return zeroed_pair::construct(storage); }

#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_031fe948(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void* fn_031fea84(void* storage) { return zeroed_pair::construct(storage); }

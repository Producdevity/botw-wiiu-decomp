#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void* fn_02a87118(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a87294(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

#include "botw/teardown.h"

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a28ed8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

extern "C" void fn_03a28f80(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

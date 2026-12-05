#include "botw/teardown.h"
#include "botw/proc_accessor.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03794a10(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03794a68(void*, const void*) { return true; }

extern "C" void fn_03794b1c(ProcAccessor* accessor);

extern "C" void fn_03794c98(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_03794b1c(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

extern "C" int fn_03794ce8(const unsigned* a, const unsigned* b) {
    if (*a < *b)
        return -1;
    return *a > *b;
}

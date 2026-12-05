#include "botw/teardown.h"

extern "C" bool fn_029c5204(void* p) { return false; }

extern "C" bool fn_029c520c(void* p) { return false; }

extern "C" bool fn_029c5218(void* p) { return true; }

extern "C" void fn_029c5344(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c5358(void* p) { return true; }

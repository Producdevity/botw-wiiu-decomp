#include "botw/teardown.h"

extern "C" int fn_029b152c(void* p) { return 3; }

extern "C" int fn_029b1534(void* p) { return 7; }

extern "C" void fn_029dcf60(void* object, unsigned flags);

extern "C" void fn_029b170c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029dcf60, 0, 0>(object, release_flags);
}

extern "C" bool fn_029b1bec(void* p) { return false; }

extern "C" bool fn_029b1bf4(void* p) { return false; }

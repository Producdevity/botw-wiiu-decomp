#include "botw/teardown.h"

extern "C" float fn_03185044(void* p) { return *(float*)((char*)p + 60); }

extern "C" void fn_03180fb8(void* object, unsigned flags);

extern "C" void fn_0318504c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03180fb8, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_031850a0(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

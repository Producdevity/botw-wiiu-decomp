#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_034a8f24(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_034a8f6c(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_034a8fb4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_034a8ffc(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" int fn_034a9418(void* object) {
    return (*(int*)((char*)object + 8)) - (*(int*)((char*)object + 12));
}

extern "C" void fn_034a9494(const int* count) {
    int remaining = *count;
    if (remaining > 0) {
        do {
            __memory_changed();
        } while (--remaining);
    }
}

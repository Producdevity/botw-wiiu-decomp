#include "botw/teardown.h"

extern "C" void fn_02b3b824(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_02b3b99c(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" void fn_02b3b9e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

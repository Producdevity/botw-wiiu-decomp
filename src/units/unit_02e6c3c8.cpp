#include "botw/teardown.h"

extern "C" void fn_02e6bf5c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e6c140(void* p, unsigned v) { *(unsigned*)((char*)p + 20) = v; }

extern "C" void fn_02e6c164(void* p, unsigned v) { *(unsigned*)((char*)p + 24) = v; }

#include "botw/teardown.h"

extern "C" void fn_03061c14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03062964(void* p, unsigned char v) { *((unsigned char*)p + 277) = v; }

extern "C" void fn_0306296c(void* p, unsigned v) { *(unsigned*)((char*)p + 368) = v; }

extern "C" unsigned char fn_03062be8(void* p) { return *((unsigned char*)p + 276); }

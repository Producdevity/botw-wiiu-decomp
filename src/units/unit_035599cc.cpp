#include "botw/teardown.h"

extern "C" void fn_035585a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03558680(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03558688(void* p) { return false; }

extern "C" bool fn_03558690(void* p) { return false; }

extern "C" bool fn_03558734(void* object) { return (*(int*)((char*)object + 120)) == 0; }

#include "botw/teardown.h"

extern "C" void fn_03510b28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03510c00(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03510c08(void* p) { return false; }

extern "C" bool fn_03510c10(void* p) { return false; }

extern "C" bool fn_03510cb4(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" void fn_03510cc4() {}

extern "C" void fn_03510d34(unsigned int* output) {
    output[1] = 0u;
    output[2] = 0u;
    output[0] = 0u;
}

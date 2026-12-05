#include "botw/teardown.h"

extern "C" void fn_0334a484(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0334a498(void* p) { return true; }

extern "C" void fn_0334a4a0(void* object) {
    *(int*)((char*)object + 36) = 0;
    *(int*)((char*)object + 40) = 0;
    *(unsigned char*)((char*)object + 45) = 0;
}

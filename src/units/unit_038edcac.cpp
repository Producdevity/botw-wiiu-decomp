#include "botw/teardown.h"

extern "C" void fn_038eb988(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038eba60(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_038eba68(void* p) { return false; }

extern "C" bool fn_038eba70(void* p) { return false; }

extern "C" bool fn_038ebb14(void* object) { return (*(int*)((char*)object + 120)) == 0; }

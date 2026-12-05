#include "botw/teardown.h"

extern "C" void fn_0352fa58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0352fb30(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_0352fb38(void* p) { return false; }

extern "C" bool fn_0352fb40(void* p) { return false; }

extern "C" bool fn_0352fbe4(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" bool fn_0352fbf4(void* p) { return *(int*)((char*)p + 312) == 3; }

extern "C" void fn_0352fce4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

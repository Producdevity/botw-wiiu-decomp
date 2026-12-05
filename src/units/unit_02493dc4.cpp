#include "botw/teardown.h"

extern "C" void fn_024936e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_024936fc(int value, void* object) {
    *(int*)((char*)object + 3980) = 0;
    *(int*)((char*)object + 3984) = 0;
}

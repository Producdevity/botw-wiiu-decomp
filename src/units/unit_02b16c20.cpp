#include "botw/teardown.h"

extern "C" void fn_02b1512c(int a0) {}

extern "C" void fn_02b151f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float data_101ab724;

extern "C" void fn_02b15418(void* object) { *(float*)((char*)object + 8) = data_101ab724; }

extern "C" float data_101ab728;

extern "C" void fn_02b15528(void* object) { *(float*)((char*)object + 12) = data_101ab728; }

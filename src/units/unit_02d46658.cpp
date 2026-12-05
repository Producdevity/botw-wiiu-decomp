#include "botw/teardown.h"

extern "C" void fn_02d46504(int a0) {}

typedef int s32;

extern "C" void fn_02d4618c(void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101e4300;

extern "C" s32** fn_02d46508(s32** object) {
    if (object != 0 || (object = (s32**)fn_0308e578(4U), object != 0)) {
        fn_02d4618c(object);
        *object = &data_101e4300;
    }
    return object;
}

extern "C" void fn_02d461cc(void* object, unsigned flags);

extern "C" void fn_02d4655c(void* object, unsigned flags) {
    teardown::destroy<fn_02d461cc, 0, 0>(object, flags);
}

extern "C" s32 data_101e4340;

extern "C" s32** fn_02d465b0(s32** object) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(4U)), ((result == 0) == 0))) {
        fn_02d4618c(result);
        *result = &data_101e4340;
    }
    return result;
}

extern "C" void fn_02d46604(void* object, unsigned flags) {
    teardown::destroy<fn_02d461cc, 0, 0>(object, flags);
}

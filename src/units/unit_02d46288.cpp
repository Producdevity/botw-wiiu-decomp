#include "botw/teardown.h"

extern "C" int fn_02d460dc(void* p) { return 12; }

typedef int s32;

extern "C" void fn_02d4618c(void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101e41e4;

extern "C" s32** fn_02d460e4(s32** object) {
    if (object != 0 || (object = (s32**)fn_0308e578(4U), object != 0)) {
        fn_02d4618c(object);
        *object = &data_101e41e4;
    }
    return object;
}

extern "C" void fn_02d461cc(void* object, unsigned flags);

extern "C" void fn_02d46138(void* object, unsigned flags) {
    teardown::destroy<fn_02d461cc, 0, 0>(object, flags);
}

extern "C" void fn_02d461cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" s32 data_101e42ec;

extern "C" s32** fn_02d461e0(s32** object) {
    if (object != 0 || (object = (s32**)fn_0308e578(4U), object != 0)) {
        fn_02d4618c(object);
        *object = &data_101e42ec;
    }
    return object;
}

extern "C" void fn_02d46234(void* object, unsigned flags) {
    teardown::destroy<fn_02d461cc, 0, 0>(object, flags);
}

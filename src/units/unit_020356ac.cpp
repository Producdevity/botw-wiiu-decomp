#include "botw/ghs_intrinsics.h"

extern "C" int fn_020346e4(void*, void*, void*);

extern "C" int fn_020351b4(int object, void* first, void* second) {
    if (fn_020346e4((void*)(object + 0x24), first, second) == 0 ||
        fn_020346e4((void*)(object + 0x70), first, (char*)second + 0x6C) == 0) {
        return 0;
    }
    return 1;
}

typedef int s32;

extern "C" void fn_02034da8(void*, void*);

extern "C" void fn_02035664(s32 base, void* context) {
    fn_02034da8((void*)(base + 0x24), context);
    fn_02034da8((void*)(base + 0x70), context);
}

extern "C" void fn_02034668(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0333b26c(void* object, unsigned flags);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02034668((char*)object + 112, 2);
        fn_02034668((char*)object + 36, 2);
        fn_0333b26c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02035798(void* object, unsigned flags) { destroy(object, flags); }

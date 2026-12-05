#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d15e8(void* p) { return false; }

extern "C" bool fn_029d15f0(void* p) { return false; }

extern "C" bool fn_029d1604(void* p) { return true; }

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x1C), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029d16b8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_029d170c(void* p) { return true; }

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_1017fdf8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d1c90(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017fdf8;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}

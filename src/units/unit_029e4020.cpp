#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"

extern "C" bool fn_029e3c30(void* p) { return false; }

extern "C" bool fn_029e3c38(void* p) { return false; }

extern "C" bool fn_029e3c44(void* p) { return true; }

extern "C" void fn_029cc964(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x48), 2U);
        fn_029cc964(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029e3cf8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_029cca00(void* context);

extern "C" void fn_029e3e90(void* context);

extern "C" void fn_029e3f38(void* context) {
    __schedule_barrier();
    fn_029cca00(context);
    fn_029e3e90(context);
}

extern "C" unsigned char data_101842cc[];

extern "C" unsigned char data_101842d4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029ccb88(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029e3fa4(void* self) {
    SafeString key;
    if (true) {
        fn_029ccb88(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101842cc;
        fn_030ff774(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101842d4;
    }
    fn_030ff740(self, (char*)self + 64, &key);
}

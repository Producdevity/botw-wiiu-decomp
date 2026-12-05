#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"

extern "C" bool fn_029daa68(void* p) { return false; }

extern "C" bool fn_029daa70(void* p) { return false; }

extern "C" bool fn_029daa78(void* p) { return true; }

extern "C" bool fn_029daa84(void* p) { return true; }

extern "C" void fn_029daa90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b565bc(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b565bc((char*)object + 0x28, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029dab68(void* object, unsigned flags) { destroy(object, flags); }

extern "C" unsigned char data_101825e8[];

extern "C" unsigned char data_101825c8[];

extern "C" unsigned char data_101825f4[];

extern "C" unsigned char data_101825dc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029dac9c(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            if (true) {
                key.vtable = &data_10263910;
                key.string = (const char*)data_101825e8;
                fn_030ff774(self, (char*)self + 20, &key);
                key.vtable = &data_10263910;
                key.string = (const char*)data_101825c8;
            }
            fn_030ff810(self, (char*)self + 24, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_101825f4;
        }
        fn_030ff810(self, (char*)self + 28, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101825e8;
        key.string = (const char*)data_101825dc;
    }
    fn_030ff740(self, (char*)self + 32, &key);
}

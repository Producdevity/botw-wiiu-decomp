#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" int fn_029ef008() { return 0; }

extern "C" int fn_029ef010() { return 0; }

extern "C" int fn_029ef018() { return 0; }

extern "C" void fn_029ef414(void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_0333bcec(void* object, unsigned flags);

extern "C" void fn_029ef454(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_029ef414(object);
        fn_030bb614((char*)object + 88, 2U);
        fn_0333bcec((char*)object + 56, 2U);
        fn_0333bcec((char*)object + 44, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

typedef int s32;

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedStateOwner {
    s32 active;
    unsigned char unknown_4[0x54];
    unsigned char lock[0x3C];
    s32 state;
};
} // namespace

extern "C" void fn_029ef78c(void* object_ptr) {
    void* lock = static_cast<LockedStateOwner*>(object_ptr)->lock;
    fn_030bb668(lock);
    if (static_cast<LockedStateOwner*>(object_ptr)->active != 0) {
        static_cast<LockedStateOwner*>(object_ptr)->state = 5;
    }
    fn_030bb69c(lock);
}

extern "C" void fn_029f49f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029f4a04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029f4a18(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

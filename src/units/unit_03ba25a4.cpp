#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03ba0ff0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ba10c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03b9d0b4(void*, int);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_03b9d0b4((char*)object + 0x3C, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_03ba12fc(void* object, unsigned flags) { destroy(object, flags); }

extern "C" int fn_03ba1350() { return 0; }

extern "C" bool fn_03ba1358(void* p) { return false; }

extern "C" bool fn_03ba1410(void* p) { return false; }

extern "C" void fn_03ba141c(void* object) {
    *(int*)object = 0;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" int fn_03ba142c(void* p) { return -1; }

extern "C" bool fn_03ba1434(void* p) { return false; }

extern "C" bool fn_03ba143c(void* p) { return false; }

#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037d790c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x140);
        fn_037d790c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_03948284(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_03628168(void*, int);

namespace {
struct TargetSequenceCallTarget {
    char unknown_0[0xC];
    void* target;
};
} // namespace

extern "C" void fn_0394931c(void* object) {
    fn_03628168(static_cast<TargetSequenceCallTarget*>(object)->target, 0);
    fn_03628168(static_cast<TargetSequenceCallTarget*>(object)->target, 1);
    fn_03628168(static_cast<TargetSequenceCallTarget*>(object)->target, 2);
}

extern "C" void fn_036282e4(void*, int);

extern "C" void fn_039494a8(void* object) {
    fn_036282e4(static_cast<TargetSequenceCallTarget*>(object)->target, 2);
    fn_036282e4(static_cast<TargetSequenceCallTarget*>(object)->target, 1);
    fn_036282e4(static_cast<TargetSequenceCallTarget*>(object)->target, 0);
}

extern "C" void fn_0394993c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03949950(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03949a24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03949af8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

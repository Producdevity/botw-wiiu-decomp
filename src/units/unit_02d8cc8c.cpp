#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" void fn_02d4b3d4(void*, int);

namespace {
struct FlagsValueResetTarget {
    char unknown_0[0x854];
    s32 flags;
    char unknown_858[0x115C];
    s32 value_19b4;
};
} // namespace

extern "C" void fn_02d8b0a8(void* object) {
    fn_02d4b3d4(object, 1);
    static_cast<FlagsValueResetTarget*>(object)->value_19b4 = 0;
    static_cast<FlagsValueResetTarget*>(object)->flags |= 0x800000;
}

extern "C" bool fn_0370e3bc(void* context, int index, int flags);

extern "C" bool fn_02d8b474(void* object, int value, int index) {
    return fn_0370e3bc(*(char**)((char*)object + 916), 1, 1);
}

extern "C" void fn_02d8ceb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02d8cf9c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02d8d070(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: write one float to two adjacent elements. Original type and symbol names are
// unknown.
extern "C" void fn_02d8d084(float* values, float value) {
    values[0] = value;
    values[1] = value;
}

extern "C" void fn_02d8d090(float* values, float value) { values[2] = value; }

extern "C" int fn_02d8d0e4() { return 2; }

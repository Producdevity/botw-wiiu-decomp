#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef signed char s8;

typedef int s32;

extern "C" void fn_0317a908(void*, void*);

extern "C" s32 data_1046ce60;

namespace {
struct FlagResetTarget {
    char unknown_0[0x26F];
    s8 flag;
};
} // namespace

extern "C" s32 fn_0317be2c(void* object) {
    if (data_1046ce60 != 0) {
        fn_0317a908((void*)(data_1046ce60 + 0x14), object);
        static_cast<FlagResetTarget*>(object)->flag = 0;
    }
    return 1;
}

extern "C" void fn_0317be7c(void*);

extern "C" void fn_0317cfe8(int value) { fn_0317be7c((void*)value); }

extern "C" void fn_0317fae0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0317faf4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0317fbc8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0317fc9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

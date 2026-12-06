#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0311f1f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0311f204(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0311f2d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0311f3ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct FlagsValueSource {
    unsigned char unknown_0[6];
    unsigned short flags;
    unsigned char unknown_8[0x24];
    int value;
};
} // namespace

extern "C" int fn_0311f664(signed char* out_flag, void* source) {
    if (source != 0) {
        *out_flag = (static_cast<FlagsValueSource*>(source)->flags >> 1) & 1;
        return static_cast<FlagsValueSource*>(source)->value;
    }
    return -1;
}

extern "C" bool fn_03122608(void* p) { return true; }

extern "C" bool fn_0312261c(void* p) { return true; }

extern "C" BufferedSafeString* fn_03122720(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_031227f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

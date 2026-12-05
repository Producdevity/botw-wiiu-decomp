#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_033e3f4c(int);

extern "C" void fn_033e4244(int value) { fn_033e3f4c(value); }

extern "C" void fn_033e5080(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_033e50b8(void* p) { return (char*)p + 124; }

extern "C" int fn_033e50d0(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_033e50dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033e50f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033e5274(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033e5288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_033e5368(void* p) { return true; }

extern "C" bool fn_033e5370(void* p) { return true; }

extern "C" void* fn_033e53b4(void* p) { return (char*)p + 64; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033e53f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033e54c8(BufferedSafeString* self, const SafeString* other) {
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

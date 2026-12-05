#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02055890(void* object, unsigned flags);

extern "C" void fn_02057c5c(void* object, unsigned flags) {
    teardown::destroy<fn_02055890, 0, 0>(object, flags);
}

extern "C" void fn_02057cb0(void* object, int value, int index) {
    *(int*)((char*)object + 228) = index;
    *(int*)((char*)object + 232) = index;
}

extern "C" void fn_020591ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_020591c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020591e8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_020592bc(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

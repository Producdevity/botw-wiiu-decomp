#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" unsigned data_1054aee0;

extern "C" float data_1054aee4;

extern "C" float data_1054aee8;

extern "C" unsigned data_1054aeec;

extern "C" const float data_1027d940;

extern "C" const float data_1027d944;

extern "C" void fn_030ed260() {
    data_1054aee0 = 0;
    data_1054aee4 = data_1027d940;
    data_1054aee8 = data_1027d944;
    data_1054aeec = 0x8004efu;
}

extern "C" void fn_030ed2a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_030ed2b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030ed388(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030ed45c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

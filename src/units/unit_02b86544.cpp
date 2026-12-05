#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02b8568c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02b85774(BufferedSafeString* self, const SafeString* other) {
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

struct Opaque_02b85cf0 {
    unsigned char padding_0[64];
    unsigned int value;
};

extern "C" bool fn_02b85cf0(const Opaque_02b85cf0* object) { return object->value != 0; }

extern "C" unsigned data_1050cd58;

extern "C" float data_1050cd5c;

extern "C" float data_1050cd60;

extern "C" unsigned data_1050cd64;

extern "C" const float data_101b0e24;

extern "C" const float data_101b0e28;

extern "C" void fn_02b86544() {
    data_1050cd58 = 0;
    data_1050cd5c = data_101b0e24;
    data_1050cd60 = data_101b0e28;
    data_1050cd64 = 0x8004efu;
}

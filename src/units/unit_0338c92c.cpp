#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" unsigned char data_1054f664[];

extern "C" void* fn_0338c614() { return data_1054f664; }

extern "C" unsigned char data_1054f638[];

extern "C" void* fn_0338c620() { return data_1054f638; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0338cad0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0338cba4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

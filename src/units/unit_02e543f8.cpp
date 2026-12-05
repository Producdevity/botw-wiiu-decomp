#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02e532f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02e533c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e541d8(int value, void* object, int index) {
    *(int*)object = (*(int*)object) | index;
}

extern "C" unsigned data_10529f58;

extern "C" float data_10529f5c;

extern "C" float data_10529f60;

extern "C" unsigned data_10529f64;

extern "C" const float data_10215ecc;

extern "C" const float data_10215ed0;

extern "C" void fn_02e543f8() {
    data_10529f58 = 0;
    data_10529f5c = data_10215ecc;
    data_10529f60 = data_10215ed0;
    data_10529f64 = 0x8004efu;
}

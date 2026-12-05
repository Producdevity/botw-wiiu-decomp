#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" unsigned data_10513b7c;

extern "C" float data_10513b80;

extern "C" float data_10513b84;

extern "C" unsigned data_10513b88;

extern "C" const float data_101c7da0;

extern "C" const float data_101c7da4;

extern "C" void fn_02c5e118() {
    data_10513b7c = 0;
    data_10513b80 = data_101c7da0;
    data_10513b84 = data_101c7da4;
    data_10513b88 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c5e240(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c5e314(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03559bd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03559ca8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03559e8c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_03559ecc() {}

extern "C" void fn_03559ed0() {}

extern "C" void fn_03580150(void* object, unsigned flags);

extern "C" void fn_0355a03c(void* object, unsigned flags) {
    teardown::destroy<fn_03580150, 0, 0>(object, flags);
}

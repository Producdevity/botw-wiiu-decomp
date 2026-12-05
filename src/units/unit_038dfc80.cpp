#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_038df3d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038df3ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" unsigned char data_10334008[];

extern "C" void fn_038df5a8(void* self, int flags) {
    unsigned char* vtable = data_10334008;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_030bbd6c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0333bcec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0333c440(void* p, unsigned v) { *(unsigned*)((char*)p + 124) = v; }

extern "C" void fn_0333c884(void* p, unsigned v) { *(unsigned*)((char*)p + 128) = v; }

extern "C" unsigned data_1054e01c;

extern "C" float data_1054e020;

extern "C" float data_1054e024;

extern "C" unsigned data_1054e028;

extern "C" const float data_102b329c;

extern "C" const float data_102b32a0;

extern "C" void fn_0333ea3c() {
    data_1054e01c = 0;
    data_1054e020 = data_102b329c;
    data_1054e024 = data_102b32a0;
    data_1054e028 = 0x8004efu;
}

extern "C" void fn_0333ead0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0333eae4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0333eaf8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0333ebcc(BufferedSafeString* self, const SafeString* other) {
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

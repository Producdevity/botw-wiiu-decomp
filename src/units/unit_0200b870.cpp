#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0200b9e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200b9fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0200bad4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0200bba8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0200bc7c(void*) { return true; }

extern "C" bool fn_0200bcb8(void*) { return false; }

extern "C" const float data_10002e4c;

extern "C" float fn_0200bcc4(void* p) { return data_10002e4c; }

extern "C" bool fn_0200bcd0(void*) { return false; }

extern "C" bool fn_0200bcd8(void*) { return false; }

extern "C" bool fn_0200bce8(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486784, data_10486788, data_10002924, Pointer,
                            data_1048678c, data_10486790, data_100028d4, Pointer, data_10485ce0,
                            data_10485ce4, data_100028c4, Token, data_10485cd8, data_10485cdc,
                            data_100028b4, Token, data_10485cd0, data_10485cd4, data_1000283c);

extern "C" bool fn_0200be8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

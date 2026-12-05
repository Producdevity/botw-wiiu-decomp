#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02779ab8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02779acc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02779ae0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02779aec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02779af8(void* p) { return false; }

extern "C" bool fn_02779b00(void* p) { return false; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02779b74(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02779c48(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a244, data_1048ccfc, data_1012a6c8, Pointer,
                            data_1048a240, data_1048b98c, data_1012a6b8, Pointer, data_10485ed8,
                            data_10486e88, data_1012a640, Pointer, data_10485ed0, data_10486d38,
                            data_1012a630);

extern "C" bool fn_02779d98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

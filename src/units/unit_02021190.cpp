#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_10004368;

namespace {
struct TableValuePair {
    int* table;
    int value;
};
} // namespace

extern "C" void fn_02018684(void* storage, int value) {
    TableValuePair* object = static_cast<TableValuePair*>(storage);

    if (object != 0 || (object = static_cast<TableValuePair*>(fn_0308e578(8U)), object != 0)) {
        object->value = value;
        object->table = &data_10004368;
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020214a4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_0202196c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02021980(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02021a54(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02021cac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02021cd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02021dd0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02021ea4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02021f8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0202212c(void*) { return false; }

extern "C" bool fn_02022144(void*) { return false; }

extern "C" bool fn_02022150(void*) { return false; }

extern "C" bool fn_02022158(void*) { return false; }

extern "C" bool fn_02022168(void*) { return false; }

extern "C" const float data_10004364;

extern "C" float fn_020222e4(void* p) { return data_10004364; }

extern "C" void fn_02022394(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104867bc, data_104867b8, data_10003f64, Pointer,
                            data_10486330, data_10486334, data_10003f34, Pointer, data_10485ce0,
                            data_10485ce4, data_10003ed4, Token, data_10485cd8, data_10485cdc,
                            data_10003eb4, Token, data_10485cd0, data_10485cd4, data_10003dc4);

extern "C" bool fn_020223a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

typedef float f32;

extern "C" void fn_02022744(void* result, void* matrix, void* scale) {
    f32* out = reinterpret_cast<f32*>(result);
    const f32* in = reinterpret_cast<const f32*>(matrix);
    const f32* factors = reinterpret_cast<const f32*>(scale);
    out[0] = in[0] * factors[0];
    out[4] = in[4] * factors[0];
    out[8] = in[8] * factors[0];
    out[1] = in[1] * factors[1];
    out[5] = in[5] * factors[1];
    out[9] = in[9] * factors[1];
    out[2] = in[2] * factors[2];
    out[6] = in[6] * factors[2];
    out[10] = in[10] * factors[2];
    out[3] = in[3];
    out[7] = in[7];
    out[11] = in[11];
}

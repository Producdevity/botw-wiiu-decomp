#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02c034c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c034d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c034ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c035c0(BufferedSafeString* self, const SafeString* other) {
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

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_101bf4f8;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_02c03694(void* storage, s32 value) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = value;
        object->vtable = &data_101bf4f8;
    }
}

extern "C" void* fn_02c036e4(void* holder);

extern "C" float fn_02e590f0(void* object);

extern "C" float fn_02e59174(float value, float amount);

extern "C" float fn_02c037e4(void* holder, float amount) {
    return fn_02e59174(fn_02e590f0(fn_02c036e4(holder)), amount);
}

extern "C" unsigned data_1050fd34;

extern "C" float data_1050fd38;

extern "C" float data_1050fd3c;

extern "C" unsigned data_1050fd40;

extern "C" const float data_101bf518;

extern "C" const float data_101bf51c;

extern "C" void fn_02c0382c() {
    data_1050fd34 = 0;
    data_1050fd38 = data_101bf518;
    data_1050fd3c = data_101bf51c;
    data_1050fd40 = 0x8004efu;
}

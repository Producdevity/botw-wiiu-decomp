#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

extern "C" void fn_034fc3a8(void*, unsigned);

struct Object;

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" s32 data_1031ee28;

extern "C" s32 data_1031ee38;

namespace {
struct ObjectLayout {
    char unknown_0[0x18];
    s32* vtable_18;
    char unknown_1c[4];
    s32* vtable_20;
};
} // namespace

extern "C" void fn_037e049c(void* object, s32 flags) {
    if (object != 0) {
        ((ObjectLayout*)object)->vtable_18 = &data_1031ee28;
        ((ObjectLayout*)object)->vtable_20 = &data_1031ee38;
        fn_034fc3a8((char*)object + 0x114, 0U);
        fn_030bb614((char*)object + 0xB8, 2U);
        fn_030bb614((char*)object + 0x7C, 2U);
        fn_030bb614((char*)object + 0x40, 2U);
        fn_037e58bc((Object*)object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_037e44ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037e4500(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037e4684(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037e4698(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037e46ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037e46c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037e4794(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037e49ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037e5338(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037e540c(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104867d4, data_1048b0d4, data_1031e800, Pointer,
                            data_10485f08, data_1048b0d8, data_1031e790, Pointer, data_10485eec,
                            data_104868ec, data_1031e780, Pointer, data_10485ee8, data_10486a8c,
                            data_1031e770);

extern "C" bool fn_037e55e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

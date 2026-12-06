#include "botw/byte_flags.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0338faf4(void* p) { return true; }

extern "C" bool fn_0338fb20(void* p) { return false; }

extern "C" const float data_102b84f4;

extern "C" float fn_0338fb64(void* p) { return data_102b84f4; }

extern "C" bool fn_0338fb70(void* p) { return false; }

extern "C" bool fn_0338fb78(void* p) { return false; }

extern "C" bool fn_0338fb88(void* p) { return false; }

extern "C" bool fn_0338fb90(void* p) { return false; }

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_037e5f68(void*);

extern "C" void fn_037fbc1c(void*);

namespace {
struct Manager {
    unsigned char unknown_0[0x349];
    u8 flag;
};
} // namespace

extern "C" void* data_1047b3fc;

extern "C" void fn_03390bfc(s32 base) {
    if (((Manager*)data_1047b3fc)->flag == 0) {
        fn_037fbc1c(0);
        fn_037e5f68((void*)(base + 0x10));
    }
}

extern "C" void fn_03390ce0(s32 base) {
    if (((Manager*)data_1047b3fc)->flag == 0) {
        fn_037fbc1c(0);
        fn_037e5f68((void*)(base + 0x40));
        fn_037e5f68((void*)(base + 0xA0));
    }
}

extern "C" void fn_03390e40(s32 base) {
    if (((Manager*)data_1047b3fc)->flag == 0) {
        fn_037fbc1c(0);
        fn_037e5f68((void*)(base + 0xD0));
    }
}

extern "C" void fn_037f0168(void*);

extern "C" void* data_1047c3c8;

extern "C" void fn_03390ff4(void) {
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
    fn_037f0168(data_1047c3c8);
}

extern "C" unsigned int fn_037e5f50(const ByteFlags* object);

extern "C" unsigned int fn_033910c0(char* value) {
    return fn_037e5f50((const ByteFlags*)(value + 208));
}

struct InferredObject;

extern "C" unsigned int fn_037e655c(const void*);

extern "C" struct InferredObject* fn_033910c8(s32 base) {
    struct InferredObject* member;
    struct InferredObject* result;

    member = (InferredObject*)(base + 0xA0);
    result = 0;
    if (fn_037e655c(member) != 0) {
        result = member;
    }
    return result;
}

extern "C" struct InferredObject* fn_03391114(s32 base) {
    struct InferredObject* member;
    struct InferredObject* result;

    member = (InferredObject*)(base + 0x130);
    result = 0;
    if (fn_037e655c(member) != 0) {
        result = member;
    }
    return result;
}

extern "C" void fn_03391334(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03391348(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0339141c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033914f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03391504(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03391518(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033915ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033916c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_033917bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03391890(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_102b8b58, Token,
                            data_10485ef8, data_10491370, data_102b8b38, Token, data_10485ef4,
                            data_10491324, data_102b8a58);

extern "C" bool fn_033918a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_03391960(void* p) { return 20; }

extern "C" int fn_03391968(void* p) { return 4; }

extern "C" int fn_03391a6c(void* p) { return 60; }

extern "C" int fn_03391a74(void* p) { return 128; }

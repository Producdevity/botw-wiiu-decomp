#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

struct Opaque_034f3144 {
    unsigned char value;
};

extern "C" unsigned int fn_034f3144(const Opaque_034f3144* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" unsigned char* fn_034f317c(unsigned char* object) { return object + 16; }

typedef int s32;

extern "C" int fn_03a64738(void*, void*);

namespace {
struct First {
    char unknown_0[4];
    void* value;
};
struct Second {
    void* value;
    void* const* vtable;
};
} // namespace

extern "C" s32 fn_034f349c(void* first, void* second) {
    ((s32 (*)(void*))((Second*)second)->vtable[7])(second);
    return fn_03a64738(((First*)first)->value, ((Second*)second)->value) != 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034f37f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034f38cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034f3a50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034f3a64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034f3a78(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034f3b4c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034f3c34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034f3c48(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034f3d1c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034f3df0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_102cffc4, Token,
                            data_10485ef8, data_10491370, data_102cffa4, Token, data_10485ef4,
                            data_10491324, data_102cfeb4);

extern "C" bool fn_034f3e04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_034f3ec0(void* p) { return 20; }

extern "C" int fn_034f3ec8(void* p) { return 4; }

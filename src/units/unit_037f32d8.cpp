#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_037eca40(void* p) { return *(unsigned*)(*(char**)((char*)p + 260) + 28) == 6u; }

struct Opaque_037ed488 {
    unsigned char unknown_0[208];
    unsigned int value;
};

extern "C" unsigned int fn_037ed488(const Opaque_037ed488* object) {
    return ((static_cast<unsigned int>(object->value) >> 2) & 0x1u);
}

typedef unsigned char u8;

typedef int s32;

struct InferredObject;

extern "C" unsigned int fn_037d7204(const void*);

namespace {
struct FirstSecondGate {
    char unknown_0[0xE0];
    InferredObject* first;
    char unknown_e4[8];
    InferredObject* second;
};
} // namespace

extern "C" u8 fn_037ee0e0(void* object) {
    s32 result = 1;

    if (fn_037d7204(static_cast<FirstSecondGate*>(object)->first) == 0 &&
        fn_037d7204(static_cast<FirstSecondGate*>(object)->second) == 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_030bb69c(void*);

extern "C" void fn_037f0948(char* object) { fn_030bb69c(object + 340); }

extern "C" int data_1046c8f4;

extern "C" unsigned char data_1047c3cc;

extern "C" void fn_030b80f0(int, int);

extern "C" int fn_037fbcf8();

extern "C" int fn_037fbff0();

extern "C" void fn_037f16dc(int unused, int value) {
    if (fn_037fbcf8() != 0) {
        fn_037fbff0();
    }
    fn_030b80f0(data_1046c8f4, value);
    if ((int)data_1047c3cc != 0) {
        fn_037fbff0();
    }
    if (fn_037fbcf8() != 0) {
        fn_037fbff0();
    }
}

extern "C" int fn_037f1748(void* object) { return *(int*)((char*)object + 4752824); }

extern "C" int fn_037f1754(int value) { return (value + 4784128) - 31296; }

extern "C" void fn_037f340c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037f3558(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037f362c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037f3700(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037f38d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037f38ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037f3900(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037f39d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037f3b58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037f3b6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037f3c50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037f3d24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037f3df8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486274;

extern "C" RuntimeTag data_10490d7c;

extern "C" const RuntimeVTable data_1031f524;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1031f524; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490d7c;
    if (data_10486274 == 0) {
        data_10486274 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_037f3e0c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" BufferedSafeString* fn_037f3ec0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037f3f94(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037f4068(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_1031f694, Token,
                            data_10485ef8, data_10491370, data_1031f5cc, Token, data_10485ef4,
                            data_10491324, data_1031f524);

extern "C" bool fn_037f407c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_037f4138(void* p) { return 20; }

extern "C" int fn_037f4140(void* p) { return 4; }

extern "C" int fn_037f43e8() { return 1; }

extern "C" int fn_037f43f0() { return 0; }

extern "C" int fn_037f43f8() { return 0; }

extern "C" int fn_037f4588(void* object, void* other) {
    *(int*)((char*)object + 12) = *(int*)((char*)other + 4);
    return 1;
}

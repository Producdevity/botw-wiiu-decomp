#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void*);

extern "C" void fn_02c0386c(int value) { fn_0378da14((void*)(value + 1920)); }

extern "C" void fn_02c03934(int value, void* object) { *(unsigned char*)((char*)object + 60) = 0; }

extern "C" void fn_02c0401c(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

typedef int s32;

extern "C" int fn_031cb284(void*);

extern "C" int data_1046d3ac;

extern "C" s32 fn_02c056b8(void) {
    if (((s32)data_1046d3ac != 0) && (fn_031cb284((void*)data_1046d3ac) != 0)) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_02c0fbb4(void*, int);

extern "C" void fn_02c05774(int value) { fn_02c0fbb4((void*)(value + 3252), 0x8000); }

extern "C" bool fn_02c05948(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02c06470(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

struct Opaque_02c06488 {
    unsigned char value;
};

extern "C" void fn_02c06488(Opaque_02c06488* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" int fn_02c07238(void*);

extern "C" void fn_037b5148(void*);

extern "C" void fn_02c07328(void* self) {
    if (fn_02c07238(self) != 0) {
        fn_037b5148(self);
    }
}

extern "C" void fn_02c091a0() {}

extern "C" float fn_02c0f358(void*);

namespace {
struct Object {
    char unknown_0[0x550];
    char source[0x34];
    float value_584;
    char unknown_588[0x34];
    float value_5bc;
    char unknown_5c0[0x34];
    float value_5f4;
    char unknown_5f8[0x34];
    float value_62c;
    char unknown_630[0x34];
    float value_664;
    char unknown_668[0x34];
    float value_69c;
};
} // namespace

extern "C" void fn_02c09664(void* object) {
    Object* self = (Object*)object;
    float value;

    value = fn_02c0f358(self->source);
    self->value_69c = value;
    self->value_664 = value;
    self->value_62c = value;
    self->value_5f4 = value;
    self->value_5bc = value;
    self->value_584 = value;
}

extern "C" bool fn_02c05948(void* p, unsigned mask);

extern "C" bool fn_02c09d00(void* object, int value) {
    return fn_02c05948((char*)object + 4125, 4);
}

extern "C" void fn_02c0d57c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c0d590(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c0d5a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c0d68c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02c0d798(void* p) { return false; }

extern "C" const float data_101bf8e0;

extern "C" float fn_02c0d7dc(void* p) { return data_101bf8e0; }

extern "C" bool fn_02c0d7e8(void* p) { return false; }

extern "C" bool fn_02c0d7f0(void* p) { return false; }

extern "C" bool fn_02c0d800(void* p) { return false; }

extern "C" bool fn_02c0d808(void* p) { return false; }

extern "C" BufferedSafeString* fn_02c0d96c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c0da40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c0db28(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486c40, data_1048e520, data_101bf648, Token,
                            data_10485cd8, data_10485cdc, data_101bf638, Token, data_10485cd0,
                            data_10485cd4, data_101bf528);

extern "C" bool fn_02c0db68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1058cf5c;

extern "C" float data_1058cf60;

extern "C" float data_1058cf64;

extern "C" unsigned data_1058cf68;

extern "C" const float data_1032bde8;

extern "C" const float data_1032bdec;

extern "C" void fn_03882070() {
    data_1058cf5c = 0;
    data_1058cf60 = data_1032bde8;
    data_1058cf64 = data_1032bdec;
    data_1058cf68 = 0x8004efu;
}

struct Object;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037e58bc(Object* object, unsigned flags);

extern "C" unsigned char data_1032be60[];

extern "C" void fn_0388213c(Object* self, int flags) {
    unsigned char* vtable = data_1032be60;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_037e58bc(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

// TYPE-UNRESOLVED flags

extern "C" void fn_038823cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038823e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0388241c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03882430(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03882504(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038825d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_038825ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038826c0(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_1032b960, Token,
                            data_10485ef8, data_10491370, data_1032b930, Token, data_10485ef4,
                            data_10491324, data_1032b8a8);

extern "C" bool fn_038827a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_03882864(void* p) { return 20; }

extern "C" int fn_0388286c(void* p) { return 4; }

extern "C" bool fn_03882874(void* p) { return false; }

extern "C" int fn_03882978(void* p) { return 32; }

extern "C" int fn_03882980(void* p) { return 16384; }

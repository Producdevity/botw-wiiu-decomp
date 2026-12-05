#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03539a70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03539b48(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03539b50(void* p) { return false; }

extern "C" bool fn_03539b58(void* p) { return false; }

extern "C" bool fn_03539bfc(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030b7184(void*, unsigned);

extern "C" unsigned char data_102db5f4[];

extern "C" void fn_0353ac8c(void* self, int flags) {
    unsigned char* vtable = data_102db5f4;
    if (self != 0) {
        *(unsigned char**)((char*)self + 52) = vtable;
        fn_030b7184(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" int fn_0353ae38(void* p) { return 4; }

extern "C" void fn_0353ae40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0353ae54(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0353af28(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0353affc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0353b180(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0353b1a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0353b1e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0353b228(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0353b2e8(void* p) { return true; }

extern "C" bool fn_0353b2f4(void* p) { return true; }

extern "C" void fn_0353b31c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0353b330(void* p) { return true; }

extern "C" void fn_0353b360(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104941cc, data_104941d0, data_102db10c, Token,
                            data_10485eec, data_104868ec, data_102db084, Token, data_10485ee8,
                            data_10486a8c, data_102db074);

extern "C" bool fn_0353b378(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_0353b4f0(void* p) { return 20; }

extern "C" int fn_0353b4f8(void* p) { return 4; }

extern "C" int fn_0353b5fc(void* p) { return 508; }

extern "C" int fn_0353b604(void* p) { return 4; }

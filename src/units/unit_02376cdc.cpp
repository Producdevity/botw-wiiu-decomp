#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023772a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023772b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02377320(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02377334(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02377348(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0237741c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02377504(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023775d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023776ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023776b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023776c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023776d0(void* p) { return false; }

extern "C" bool fn_023776d8(void* p) { return false; }

extern "C" bool fn_023776e0(void* p) { return true; }

extern "C" bool fn_023776e8(void* p) { return false; }

extern "C" bool fn_023776f0(void* p) { return false; }

extern "C" bool fn_023776f8(void* p) { return true; }

extern "C" void* fn_02377704(void*, void*) { return 0; }

extern "C" int fn_0237770c(const void*) { return 0; }

extern "C" bool fn_02377714(void* p) { return true; }

extern "C" void* fn_0237771c(const void*) { return 0; }

extern "C" bool fn_02377724(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02377738(void*) {}

extern "C" void* fn_0237773c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02377744(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a238, data_1048a23c, data_10092c88, Token,
                            data_10485ed4, data_10486d3c, data_10092b70, Token, data_10485ed0,
                            data_10486d38, data_10092b60);

extern "C" bool fn_0237774c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02303764(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02303778(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02303874(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02303948(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0230395c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02303a30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02303b04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02303b10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02303b1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02303b28(void* p) { return false; }

extern "C" bool fn_02303b30(void* p) { return false; }

extern "C" bool fn_02303b38(void* p) { return true; }

extern "C" bool fn_02303b40(void* p) { return false; }

extern "C" bool fn_02303b48(void* p) { return true; }

extern "C" void* fn_02303b54(void*, void*) { return 0; }

extern "C" int fn_02303b5c(const void*) { return 0; }

extern "C" bool fn_02303b64(void* p) { return true; }

extern "C" void* fn_02303b6c(const void*) { return 0; }

extern "C" bool fn_02303b74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02303b88(void*) {}

extern "C" void* fn_02303b8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02303b94(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b84, data_10489b80, data_1007eaa8, Token,
                            data_10485ed4, data_10486d3c, data_1007e9b8, Token, data_10485ed0,
                            data_10486d38, data_1007e9a8);

extern "C" bool fn_02303b9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

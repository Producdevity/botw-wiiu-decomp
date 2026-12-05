#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0226196c(void* p) { return true; }

extern "C" void fn_02262818(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02262900(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_022629d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022629e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022629ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022629f8(void* p) { return false; }

extern "C" bool fn_02262a00(void* p) { return false; }

extern "C" bool fn_02262a08(void* p) { return true; }

extern "C" bool fn_02262a10(void* p) { return false; }

extern "C" bool fn_02262a18(void* p) { return false; }

extern "C" bool fn_02262a20(void* p) { return true; }

extern "C" void* fn_02262a2c(void*, void*) { return 0; }

extern "C" int fn_02262a34(const void*) { return 0; }

extern "C" bool fn_02262a3c(void* p) { return true; }

extern "C" void* fn_02262a44(const void*) { return 0; }

extern "C" bool fn_02262a4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02262a60(void*) {}

extern "C" void* fn_02262a64(const void*, unsigned int) { return 0; }

extern "C" bool fn_02262a6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104891a4, data_104891a0, data_10065860, Token,
                            data_10485ed4, data_10486d3c, data_100657d8, Token, data_10485ed0,
                            data_10486d38, data_100657c8);

extern "C" bool fn_02262b28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

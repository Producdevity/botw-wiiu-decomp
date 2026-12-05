#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0224042c(const unsigned char*) { return false; }

extern "C" void fn_02242878(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0224288c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_022428b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02242988(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02242a5c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02242aa0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02242aac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02242ab8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02242ac4(void* p) { return false; }

extern "C" bool fn_02242acc(void* p) { return false; }

extern "C" bool fn_02242ad4(void* p) { return true; }

extern "C" bool fn_02242adc(void* p) { return false; }

extern "C" bool fn_02242ae4(void* p) { return false; }

extern "C" bool fn_02242aec(void* p) { return true; }

extern "C" void* fn_02242af8(void*, void*) { return 0; }

extern "C" int fn_02242b00(const void*) { return 0; }

extern "C" bool fn_02242b08(void* p) { return true; }

extern "C" void* fn_02242b10(const void*) { return 0; }

extern "C" bool fn_02242b18(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02242b2c(void*) {}

extern "C" void* fn_02242b30(const void*, unsigned int) { return 0; }

extern "C" bool fn_02242cc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f98, data_10488f9c, data_1005fa04, Token,
                            data_10485ed4, data_10486d3c, data_1005f9e4, Token, data_10485ed0,
                            data_10486d38, data_1005f96c);

extern "C" bool fn_02242cd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

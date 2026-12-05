#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0239fb88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0239fe24(void* p) { return true; }

extern "C" void fn_023a07a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023a07b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023a07c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023a098c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023a0a60(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023a0aa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a0ab0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a0abc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a0ac8(void* p) { return false; }

extern "C" bool fn_023a0ad0(void* p) { return false; }

extern "C" bool fn_023a0ae0(void* p) { return false; }

extern "C" bool fn_023a0ae8(void* p) { return false; }

extern "C" bool fn_023a0af0(void* p) { return true; }

extern "C" void* fn_023a0afc(void*, void*) { return 0; }

extern "C" int fn_023a0b04(const void*) { return 0; }

extern "C" bool fn_023a0b0c(void* p) { return true; }

extern "C" void* fn_023a0b14(const void*) { return 0; }

extern "C" bool fn_023a0b1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a0b30(void*) {}

extern "C" void* fn_023a0b34(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a0e80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a48c, data_1048a490, data_1009a0b8, Token,
                            data_10485ed4, data_10486d3c, data_1009a0a8, Token, data_10485ed0,
                            data_10486d38, data_1009a098);

extern "C" bool fn_023a0e88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

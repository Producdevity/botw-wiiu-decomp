#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023483c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02348418(void* p) { return true; }

extern "C" void fn_02348bb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02348bc4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02348c98(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02348d6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02348d80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02348d8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02348d98(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02348da4(void* p) { return false; }

extern "C" bool fn_02348dac(void* p) { return false; }

extern "C" bool fn_02348db4(void* p) { return true; }

extern "C" bool fn_02348dbc(void* p) { return false; }

extern "C" bool fn_02348dc4(void* p) { return false; }

extern "C" bool fn_02348dcc(void* p) { return true; }

extern "C" void* fn_02348dd8(void*, void*) { return 0; }

extern "C" int fn_02348de0(const void*) { return 0; }

extern "C" bool fn_02348de8(void* p) { return true; }

extern "C" void* fn_02348df0(const void*) { return 0; }

extern "C" bool fn_02348df8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02348e0c(void*) {}

extern "C" void* fn_02348e10(const void*, unsigned int) { return 0; }

extern "C" bool fn_02348fc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fcc, data_10489fd0, data_1008b7cc, Token,
                            data_10485ed4, data_10486d3c, data_1008b7bc, Token, data_10485ed0,
                            data_10486d38, data_1008b7ac);

extern "C" bool fn_02348fd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

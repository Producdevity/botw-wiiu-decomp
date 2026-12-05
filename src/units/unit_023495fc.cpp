#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02349150(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023491a4(void* p) { return true; }

extern "C" void fn_02349810(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02349824(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023498f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023499cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023499e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023499ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023499f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02349a04(void* p) { return false; }

extern "C" bool fn_02349a0c(void* p) { return false; }

extern "C" bool fn_02349a14(void* p) { return true; }

extern "C" bool fn_02349a1c(void* p) { return false; }

extern "C" bool fn_02349a24(void* p) { return false; }

extern "C" bool fn_02349a2c(void* p) { return true; }

extern "C" void* fn_02349a38(void*, void*) { return 0; }

extern "C" int fn_02349a40(const void*) { return 0; }

extern "C" bool fn_02349a48(void* p) { return true; }

extern "C" void* fn_02349a50(const void*) { return 0; }

extern "C" bool fn_02349a58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02349a6c(void*) {}

extern "C" void* fn_02349a70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02349c28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fd4, data_10489fd8, data_1008b998, Token,
                            data_10485ed4, data_10486d3c, data_1008b988, Token, data_10485ed0,
                            data_10486d38, data_1008b978);

extern "C" bool fn_02349c30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

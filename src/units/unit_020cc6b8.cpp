#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020cbbd0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020cbc24(void* p) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020cc7f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_020cc8c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020cc8dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020cc920(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020cc92c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020cc938(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020cc944(void* p) { return false; }

extern "C" bool fn_020cc94c(void* p) { return false; }

extern "C" bool fn_020cc954(void* p) { return true; }

extern "C" bool fn_020cc95c(void* p) { return false; }

extern "C" bool fn_020cc964(void* p) { return false; }

extern "C" bool fn_020cc96c(void* p) { return true; }

extern "C" void* fn_020cc978(void*, void*) { return 0; }

extern "C" int fn_020cc980(const void*) { return 0; }

extern "C" bool fn_020cc988(void* p) { return true; }

extern "C" void* fn_020cc990(const void*) { return 0; }

extern "C" bool fn_020cc998(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020cc9ac(void*) {}

extern "C" void* fn_020cc9b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ccb48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487504, data_10487500, data_1001896c, Token,
                            data_10485ed4, data_10486d3c, data_1001895c, Token, data_10485ed0,
                            data_10486d38, data_1001894c);

extern "C" bool fn_020ccb50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

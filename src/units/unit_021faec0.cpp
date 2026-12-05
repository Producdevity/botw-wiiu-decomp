#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

// Observed behavior: set bit 2 in byte at offset 11. Original types and names are unknown.
extern "C" void fn_021fa874(unsigned char* object) { object[11] |= 4; }

extern "C" unsigned data_104aba78;

extern "C" float data_104aba7c;

extern "C" float data_104aba80;

extern "C" unsigned data_104aba84;

extern "C" const float data_100500ec;

extern "C" const float data_100500f0;

extern "C" void fn_021faec0() {
    data_104aba78 = 0;
    data_104aba7c = data_100500ec;
    data_104aba80 = data_100500f0;
    data_104aba84 = 0x8004efu;
}

extern "C" void fn_021faf50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021fb038(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_021fb10c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fb118(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fb124(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fb130(void* p) { return false; }

extern "C" bool fn_021fb138(void* p) { return false; }

extern "C" bool fn_021fb140(void* p) { return true; }

extern "C" bool fn_021fb148(void* p) { return false; }

extern "C" bool fn_021fb150(void* p) { return false; }

extern "C" bool fn_021fb158(void* p) { return true; }

extern "C" void* fn_021fb164(void*, void*) { return 0; }

extern "C" int fn_021fb16c(const void*) { return 0; }

extern "C" bool fn_021fb174(void* p) { return true; }

extern "C" void* fn_021fb17c(const void*) { return 0; }

extern "C" bool fn_021fb184(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fb198(void*) {}

extern "C" void* fn_021fb19c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fb1a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104889f0, data_104889f4, data_10050020, Token,
                            data_10485ed4, data_10486d3c, data_10050010, Token, data_10485ed0,
                            data_10486d38, data_10050000);

extern "C" bool fn_021fb1ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02347730(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02347784(void* p) { return true; }

extern "C" void fn_02347dec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02347e00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02347ed4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02347fa8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02347fbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02347fc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02347fd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02347fe0(void* p) { return false; }

extern "C" bool fn_02347fe8(void* p) { return false; }

extern "C" bool fn_02347ff0(void* p) { return true; }

extern "C" bool fn_02347ff8(void* p) { return false; }

extern "C" bool fn_02348000(void* p) { return false; }

extern "C" bool fn_02348008(void* p) { return true; }

extern "C" void* fn_02348014(void*, void*) { return 0; }

extern "C" int fn_0234801c(const void*) { return 0; }

extern "C" bool fn_02348024(void* p) { return true; }

extern "C" void* fn_0234802c(const void*) { return 0; }

extern "C" bool fn_02348034(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02348048(void*) {}

extern "C" void* fn_0234804c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02348204(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fc4, data_10489fc8, data_1008b60c, Token,
                            data_10485ed4, data_10486d3c, data_1008b5fc, Token, data_10485ed0,
                            data_10486d38, data_1008b5ec);

extern "C" bool fn_0234820c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

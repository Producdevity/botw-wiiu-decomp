#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e0e4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_021e0ea0(void* context);

extern "C" int fn_021e11bc(void* context) {
    fn_021e0ea0(context);
    return true;
}

extern "C" bool fn_021e11e0(void* p) { return true; }

extern "C" bool fn_021e16b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e16c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e16cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e16d8(void* p) { return false; }

extern "C" bool fn_021e16e0(void* p) { return false; }

extern "C" bool fn_021e16f0(void* p) { return false; }

extern "C" bool fn_021e16f8(void* p) { return false; }

extern "C" bool fn_021e1700(void* p) { return true; }

extern "C" void* fn_021e170c(void*, void*) { return 0; }

extern "C" int fn_021e1714(const void*) { return 0; }

extern "C" bool fn_021e171c(void* p) { return true; }

extern "C" void* fn_021e1724(const void*) { return 0; }

extern "C" bool fn_021e172c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e1740(void*) {}

extern "C" void* fn_021e1744(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e1900(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021e19f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021e1ac4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048879c, data_104887a0, data_1004a664, Token,
                            data_10485ed4, data_10486d3c, data_1004a654, Token, data_10485ed0,
                            data_10486d38, data_1004a644);

extern "C" bool fn_021e1ad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

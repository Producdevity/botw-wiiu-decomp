#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b2000(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021b2054(void* p) { return true; }

extern "C" void fn_021b30e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021b30f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_021b31cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021b32a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_021b32b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b32f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b3304(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b3310(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b331c(void* p) { return false; }

extern "C" bool fn_021b3324(void* p) { return false; }

extern "C" bool fn_021b332c(void* p) { return true; }

extern "C" bool fn_021b3334(void* p) { return false; }

extern "C" bool fn_021b333c(void* p) { return false; }

extern "C" bool fn_021b3344(void* p) { return true; }

extern "C" void* fn_021b3350(void*, void*) { return 0; }

extern "C" int fn_021b3358(const void*) { return 0; }

extern "C" bool fn_021b3360(void* p) { return true; }

extern "C" void* fn_021b3368(const void*) { return 0; }

extern "C" bool fn_021b3370(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b3384(void*) {}

extern "C" void* fn_021b3388(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b36d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488438, data_1048843c, data_100402ec, Token,
                            data_10485ed4, data_10486d3c, data_100402dc, Token, data_10485ed0,
                            data_10486d38, data_100402cc);

extern "C" bool fn_021b36ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

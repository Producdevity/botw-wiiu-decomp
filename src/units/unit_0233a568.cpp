#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02339778(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023397cc(void* p) { return true; }

extern "C" void fn_0233a5d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0233a6b8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0233a78c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0233a7d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233a7dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233a7e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233a7f4(void* p) { return false; }

extern "C" bool fn_0233a7fc(void* p) { return false; }

extern "C" bool fn_0233a804(void* p) { return true; }

extern "C" bool fn_0233a80c(void* p) { return false; }

extern "C" bool fn_0233a814(void* p) { return false; }

extern "C" bool fn_0233a81c(void* p) { return true; }

extern "C" void* fn_0233a828(void*, void*) { return 0; }

extern "C" int fn_0233a830(const void*) { return 0; }

extern "C" bool fn_0233a838(void* p) { return true; }

extern "C" void* fn_0233a840(const void*) { return 0; }

extern "C" bool fn_0233a848(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233a85c(void*) {}

extern "C" void* fn_0233a860(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233a9f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ec8, data_10489ec4, data_100881e4, Token,
                            data_10485ed4, data_10486d3c, data_100881d4, Token, data_10485ed0,
                            data_10486d38, data_100881c4);

extern "C" bool fn_0233aa00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

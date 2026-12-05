#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021aca64(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021acab8(void* p) { return true; }

extern "C" void fn_021ad618(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_021ad62c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021ad670(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ad67c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ad688(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ad694(void* p) { return false; }

extern "C" bool fn_021ad69c(void* p) { return false; }

extern "C" bool fn_021ad6a4(void* p) { return true; }

extern "C" bool fn_021ad6ac(void* p) { return false; }

extern "C" bool fn_021ad6b4(void* p) { return false; }

extern "C" bool fn_021ad6bc(void* p) { return true; }

extern "C" void* fn_021ad6c8(void*, void*) { return 0; }

extern "C" int fn_021ad6d0(const void*) { return 0; }

extern "C" bool fn_021ad6d8(void* p) { return true; }

extern "C" void* fn_021ad6e0(const void*) { return 0; }

extern "C" bool fn_021ad6e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ad6fc(void*) {}

extern "C" void* fn_021ad700(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ada48(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021adb24(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883fc, data_10488400, data_1003f5f0, Token,
                            data_10485ed4, data_10486d3c, data_1003f5e0, Token, data_10485ed0,
                            data_10486d38, data_1003f5d0);

extern "C" bool fn_021adbf8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

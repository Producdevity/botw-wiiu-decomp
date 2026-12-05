#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b55550(int value, int result);

extern "C" void fn_0221c7ac(int value, int index) { fn_02b55550(value + 64, index); }

extern "C" void fn_02b5570c(int value, int result);

extern "C" void fn_0221c7b4(int value, int index) { fn_02b5570c(value + 64, index); }

extern "C" void fn_0221c9fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0221cae4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0221cbb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221cbc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221cbd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221cbdc(void* p) { return false; }

extern "C" bool fn_0221cbe4(void* p) { return false; }

extern "C" bool fn_0221cbec(void* p) { return true; }

extern "C" bool fn_0221cbf4(void* p) { return false; }

extern "C" bool fn_0221cbfc(void* p) { return false; }

extern "C" bool fn_0221cc04(void* p) { return true; }

extern "C" void* fn_0221cc10(void*, void*) { return 0; }

extern "C" int fn_0221cc18(const void*) { return 0; }

extern "C" bool fn_0221cc20(void* p) { return true; }

extern "C" void* fn_0221cc28(const void*) { return 0; }

extern "C" bool fn_0221cc30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221cc44(void*) {}

extern "C" void* fn_0221cc48(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221cc50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488d84, data_10488d88, data_1005894c, Pointer,
                            data_10488978, data_1048897c, data_1005893c, Pointer, data_10485ed4,
                            data_10486d3c, data_1005892c, Pointer, data_10485ed0, data_10486d38,
                            data_1005891c);

extern "C" bool fn_0221cc58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

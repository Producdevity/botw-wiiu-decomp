#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0225c790(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0225c878(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0225c94c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0225c990(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225c99c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225c9a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225c9b4(void* p) { return false; }

extern "C" bool fn_0225c9bc(void* p) { return false; }

extern "C" bool fn_0225c9c4(void* p) { return true; }

extern "C" bool fn_0225c9cc(void* p) { return false; }

extern "C" bool fn_0225c9d4(void* p) { return false; }

extern "C" bool fn_0225c9dc(void* p) { return true; }

extern "C" void* fn_0225c9e8(void*, void*) { return 0; }

extern "C" int fn_0225c9f0(const void*) { return 0; }

extern "C" bool fn_0225c9f8(void* p) { return true; }

extern "C" void* fn_0225ca00(const void*) { return 0; }

extern "C" bool fn_0225ca08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225ca1c(void*) {}

extern "C" void* fn_0225ca20(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225cbb8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104890fc, data_104890f8, data_100641f8, Pointer,
                            data_10488d84, data_10488d88, data_100641e8, Pointer, data_10488978,
                            data_1048897c, data_100641d8, Token, data_10485ed4, data_10486d3c,
                            data_100641c8, Token, data_10485ed0, data_10486d38, data_100641b8);

extern "C" bool fn_0225cbc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

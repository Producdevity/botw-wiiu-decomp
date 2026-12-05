#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02155210(void* p) { return true; }

extern "C" void fn_0215669c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02156784(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02156858(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0215689c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021568a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021568b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021568c0(void* p) { return false; }

extern "C" bool fn_021568c8(void* p) { return false; }

extern "C" bool fn_021568d0(void* p) { return true; }

extern "C" bool fn_021568d8(void* p) { return false; }

extern "C" bool fn_021568e0(void* p) { return false; }

extern "C" bool fn_021568e8(void* p) { return true; }

extern "C" void* fn_021568f4(void*, void*) { return 0; }

extern "C" int fn_021568fc(const void*) { return 0; }

extern "C" bool fn_02156904(void* p) { return true; }

extern "C" void* fn_0215690c(const void*) { return 0; }

extern "C" bool fn_02156914(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02156928(void*) {}

extern "C" void* fn_0215692c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02156ac4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e0c, data_10487e08, data_1002fb80, Token,
                            data_10485ed4, data_10486d3c, data_1002fb70, Token, data_10485ed0,
                            data_10486d38, data_1002fb60);

extern "C" bool fn_02156acc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

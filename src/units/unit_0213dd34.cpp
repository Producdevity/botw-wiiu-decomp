#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0213d8a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0213d8f4(void* p) { return true; }

extern "C" bool fn_0213e44c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213e458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213e464(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213e470(void* p) { return false; }

extern "C" bool fn_0213e478(void* p) { return false; }

extern "C" bool fn_0213e480(void* p) { return true; }

extern "C" bool fn_0213e488(void* p) { return false; }

extern "C" bool fn_0213e490(void* p) { return false; }

extern "C" bool fn_0213e498(void* p) { return true; }

extern "C" void* fn_0213e4a4(void*, void*) { return 0; }

extern "C" int fn_0213e4ac(const void*) { return 0; }

extern "C" bool fn_0213e4b4(void* p) { return true; }

extern "C" void* fn_0213e4bc(const void*) { return 0; }

extern "C" bool fn_0213e4c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0213e4d8(void*) {}

extern "C" void* fn_0213e4dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0213e694(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0213e784(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0213e858(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c14, data_10487c18, data_1002aed0, Token,
                            data_10485ed4, data_10486d3c, data_1002aec0, Token, data_10485ed0,
                            data_10486d38, data_1002aeb0);

extern "C" bool fn_0213e86c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

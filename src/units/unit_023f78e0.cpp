#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023f55e8(void* p) { return true; }

extern "C" void fn_023f7b1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023f7c04(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" bool fn_023f7cd8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f7ce4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f7cf0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f7cfc(void* p) { return false; }

extern "C" bool fn_023f7d04(void* p) { return false; }

extern "C" bool fn_023f7d0c(void* p) { return true; }

extern "C" bool fn_023f7d14(void* p) { return false; }

extern "C" bool fn_023f7d1c(void* p) { return false; }

extern "C" bool fn_023f7d24(void* p) { return true; }

extern "C" void* fn_023f7d30(void*, void*) { return 0; }

extern "C" int fn_023f7d38(const void*) { return 0; }

extern "C" bool fn_023f7d40(void* p) { return true; }

extern "C" void* fn_023f7d48(const void*) { return 0; }

extern "C" bool fn_023f7d50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f7d64(void*) {}

extern "C" void* fn_023f7d68(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f7d70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a940, data_1048a944, data_100a8be4, Token,
                            data_10485ed4, data_10486d3c, data_100a8b6c, Token, data_10485ed0,
                            data_10486d38, data_100a8af4);

extern "C" bool fn_023f7d78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

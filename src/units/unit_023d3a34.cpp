#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023d30ac(void* p) { return true; }

extern "C" bool fn_023d3c5c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023d3ca0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023d3ce4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d3cf0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d3cfc(void* p) { return false; }

extern "C" bool fn_023d3d04(void* p) { return false; }

extern "C" bool fn_023d3d0c(void* p) { return true; }

extern "C" bool fn_023d3d14(void* p) { return false; }

extern "C" bool fn_023d3d1c(void* p) { return false; }

extern "C" bool fn_023d3d24(void* p) { return true; }

extern "C" void* fn_023d3d30(void*, void*) { return 0; }

extern "C" int fn_023d3d38(const void*) { return 0; }

extern "C" bool fn_023d3d40(void* p) { return true; }

extern "C" void* fn_023d3d48(const void*) { return 0; }

extern "C" bool fn_023d3d50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d3d64(void*) {}

extern "C" void* fn_023d3d68(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d4090(void*, const void*) { return true; }

extern "C" void fn_023d41f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023d4254(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023d4328(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023d43fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a788, data_1048a78c, data_100a3690, Token,
                            data_10485ed4, data_10486d3c, data_100a3618, Token, data_10485ed0,
                            data_10486d38, data_100a3608);

extern "C" bool fn_023d4410(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

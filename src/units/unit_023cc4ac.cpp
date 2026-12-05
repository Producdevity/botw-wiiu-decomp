#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023caf58(void* p) { return true; }

extern "C" bool fn_023cc6f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023cc738(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023cc77c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023cc7c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023cc7cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023cc7d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023cc7e4(void* p) { return false; }

extern "C" bool fn_023cc7ec(void* p) { return false; }

extern "C" bool fn_023cc7f4(void* p) { return true; }

extern "C" bool fn_023cc7fc(void* p) { return false; }

extern "C" bool fn_023cc804(void* p) { return false; }

extern "C" bool fn_023cc80c(void* p) { return true; }

extern "C" void* fn_023cc818(void*, void*) { return 0; }

extern "C" int fn_023cc820(const void*) { return 0; }

extern "C" bool fn_023cc828(void* p) { return true; }

extern "C" void* fn_023cc830(const void*) { return 0; }

extern "C" bool fn_023cc838(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023cc84c(void*) {}

extern "C" void* fn_023cc850(const void*, unsigned int) { return 0; }

extern "C" bool fn_023cceb8(void*, const void*) { return true; }

extern "C" void fn_023cd018(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023cd07c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023cd150(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023cd224(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a734, data_1048a738, data_100a2604, Token,
                            data_10485ed4, data_10486d3c, data_100a258c, Token, data_10485ed0,
                            data_10486d38, data_100a257c);

extern "C" bool fn_023cd238(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

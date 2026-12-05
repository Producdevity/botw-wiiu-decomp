#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023d45f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023d464c(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023d6048(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023d611c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023d6130(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023d6174(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023d61b8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023d61fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_023d6240(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d624c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d6258(void* p) { return false; }

extern "C" bool fn_023d6260(void* p) { return false; }

extern "C" bool fn_023d6268(void* p) { return true; }

extern "C" bool fn_023d6270(void* p) { return false; }

extern "C" bool fn_023d6278(void* p) { return false; }

extern "C" bool fn_023d6280(void* p) { return true; }

extern "C" void* fn_023d628c(void*, void*) { return 0; }

extern "C" int fn_023d6294(const void*) { return 0; }

extern "C" bool fn_023d629c(void* p) { return true; }

extern "C" void* fn_023d62a4(const void*) { return 0; }

extern "C" bool fn_023d62ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d62c0(void*) {}

extern "C" void* fn_023d62c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d690c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a774, data_1048a778, data_100a387c, Token,
                            data_10485ed4, data_10486d3c, data_100a386c, Token, data_10485ed0,
                            data_10486d38, data_100a385c);

extern "C" bool fn_023d6914(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

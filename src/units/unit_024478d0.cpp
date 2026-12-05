#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02447234(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02447288(void* p) { return true; }

extern "C" bool fn_02448000(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02448044(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02448050(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244805c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02448068(void* p) { return false; }

extern "C" bool fn_02448070(void* p) { return false; }

extern "C" bool fn_02448078(void* p) { return true; }

extern "C" bool fn_02448080(void* p) { return false; }

extern "C" bool fn_02448088(void* p) { return false; }

extern "C" bool fn_02448090(void* p) { return true; }

extern "C" void* fn_0244809c(void*, void*) { return 0; }

extern "C" int fn_024480a4(const void*) { return 0; }

extern "C" bool fn_024480ac(void* p) { return true; }

extern "C" void* fn_024480b4(const void*) { return 0; }

extern "C" bool fn_024480bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024480d0(void*) {}

extern "C" void* fn_024480d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244841c(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0244850c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024485e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae04, data_1048ae08, data_100b7308, Token,
                            data_10485ed4, data_10486d3c, data_100b72f8, Token, data_10485ed0,
                            data_10486d38, data_100b72e8);

extern "C" bool fn_02448678(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

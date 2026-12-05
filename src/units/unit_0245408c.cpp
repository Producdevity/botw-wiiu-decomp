#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024539a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024539fc(void* p) { return true; }

extern "C" bool fn_024542b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_024542f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0245433c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02454380(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245438c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02454398(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024543a4(void* p) { return false; }

extern "C" bool fn_024543ac(void* p) { return false; }

extern "C" bool fn_024543b4(void* p) { return true; }

extern "C" bool fn_024543bc(void* p) { return false; }

extern "C" bool fn_024543c4(void* p) { return false; }

extern "C" bool fn_024543cc(void* p) { return true; }

extern "C" void* fn_024543d8(void*, void*) { return 0; }

extern "C" int fn_024543e0(const void*) { return 0; }

extern "C" bool fn_024543e8(void* p) { return true; }

extern "C" void* fn_024543f0(const void*) { return 0; }

extern "C" bool fn_024543f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245440c(void*) {}

extern "C" void* fn_02454410(const void*, unsigned int) { return 0; }

extern "C" bool fn_02454a78(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02454b68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02454c3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aedc, data_1048aee0, data_100b9b28, Token,
                            data_10485ed4, data_10486d3c, data_100b9b18, Token, data_10485ed0,
                            data_10486d38, data_100b9b08);

extern "C" bool fn_02454c50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

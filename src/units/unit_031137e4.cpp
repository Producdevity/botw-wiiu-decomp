#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_031135a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03113efc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03113f08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03113f14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03113f20(void* p) { return false; }

extern "C" bool fn_03113f28(void* p) { return false; }

extern "C" bool fn_03113f30(void* p) { return true; }

extern "C" bool fn_03113f38(void* p) { return true; }

extern "C" bool fn_03113f44(void* p) { return false; }

extern "C" bool fn_03113f4c(void* p) { return false; }

extern "C" bool fn_03113f54(void* p) { return true; }

extern "C" void* fn_03113f60(void*, void*) { return 0; }

extern "C" int fn_03113f68(const void*) { return 0; }

extern "C" bool fn_03113f70(void* p) { return true; }

extern "C" void* fn_03113f78(const void*) { return 0; }

extern "C" bool fn_03113f80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03113f94(void*) {}

extern "C" void* fn_03113f98(const void*, unsigned int) { return 0; }

extern "C" bool fn_03113fa4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd04, data_104925d8, data_10281548, Token,
                            data_10485ed4, data_10486d3c, data_10281538, Token, data_10485ed0,
                            data_10486d38, data_10281528);

extern "C" bool fn_03113fac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03114068(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0311407c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03114150(BufferedSafeString* self, const SafeString* other) {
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

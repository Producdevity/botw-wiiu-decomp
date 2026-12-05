#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0243c0b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0243c108(void* p) { return true; }

extern "C" void fn_0243e9b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0243e9c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0243e9dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0243ea20(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0243ea64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0243ea70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0243ea7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0243ea88(void* p) { return false; }

extern "C" bool fn_0243ea90(void* p) { return false; }

extern "C" bool fn_0243ea98(void* p) { return true; }

extern "C" bool fn_0243eaa0(void* p) { return false; }

extern "C" bool fn_0243eaa8(void* p) { return false; }

extern "C" bool fn_0243eab0(void* p) { return true; }

extern "C" void* fn_0243eabc(void*, void*) { return 0; }

extern "C" int fn_0243eac4(const void*) { return 0; }

extern "C" bool fn_0243eacc(void* p) { return true; }

extern "C" void* fn_0243ead4(const void*) { return 0; }

extern "C" bool fn_0243eadc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0243eaf0(void*) {}

extern "C" void* fn_0243eaf4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0243efcc(void*, const void*) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0243efd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0243f0a8(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ad94, data_1048ad98, data_100b5654, Token,
                            data_10485ed4, data_10486d3c, data_100b55dc, Token, data_10485ed0,
                            data_10486d38, data_100b55cc);

extern "C" bool fn_0243f190(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0243f24c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02384684(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0238525c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02385268(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02385274(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02385280(void* p) { return false; }

extern "C" bool fn_02385288(void* p) { return false; }

extern "C" bool fn_02385290(void* p) { return true; }

extern "C" bool fn_02385298(void* p) { return false; }

extern "C" bool fn_023852a0(void* p) { return false; }

extern "C" bool fn_023852a8(void* p) { return true; }

extern "C" void* fn_023852b4(void*, void*) { return 0; }

extern "C" int fn_023852bc(const void*) { return 0; }

extern "C" bool fn_023852c4(void* p) { return true; }

extern "C" void* fn_023852cc(const void*) { return 0; }

extern "C" bool fn_023852d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023852e8(void*) {}

extern "C" void* fn_023852ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_023852f4(void*, const void*) { return true; }

extern "C" void fn_023852fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02385310(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023853e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023854b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_023854cc(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2e0, data_1048a2e4, data_10094c84, Token,
                            data_10485ed4, data_10486d3c, data_10094c0c, Token, data_10485ed0,
                            data_10486d38, data_10094bfc);

extern "C" bool fn_0238550c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

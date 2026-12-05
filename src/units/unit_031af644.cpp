#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_031aed94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_031aede8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_031aeebc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_031aefa4(void* storage) {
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

extern "C" void fn_031af0a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_031af0fc(void* p) { return true; }

extern "C" bool fn_031afd5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_031afd68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_031afd74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_031afd80(void* p) { return false; }

extern "C" bool fn_031afd88(void* p) { return false; }

extern "C" bool fn_031afd90(void* p) { return true; }

extern "C" bool fn_031afd98(void* p) { return false; }

extern "C" bool fn_031afda0(void* p) { return false; }

extern "C" bool fn_031afda8(void* p) { return true; }

extern "C" void* fn_031afdb4(void*, void*) { return 0; }

extern "C" int fn_031afdbc(const void*) { return 0; }

extern "C" bool fn_031afdc4(void* p) { return true; }

extern "C" void* fn_031afdcc(const void*) { return 0; }

extern "C" bool fn_031afdd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_031afde8(void*) {}

extern "C" void* fn_031afdec(const void*, unsigned int) { return 0; }

extern "C" bool fn_031affa4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdac, data_10492814, data_1028e228, Token,
                            data_10485ed4, data_10486d3c, data_1028e218, Token, data_10485ed0,
                            data_10486d38, data_1028e208);

extern "C" bool fn_031affac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03267418(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032674ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032675c0(void* object, unsigned flags) {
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

extern "C" void* fn_032675d4(void* storage) {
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

extern "C" unsigned data_1054c928;

extern "C" float data_1054c92c;

extern "C" float data_1054c930;

extern "C" unsigned data_1054c934;

extern "C" const float data_1029a8a4;

extern "C" const float data_1029a8a8;

extern "C" void fn_03268118() {
    data_1054c928 = 0;
    data_1054c92c = data_1029a8a4;
    data_1054c930 = data_1029a8a8;
    data_1054c934 = 0x8004efu;
}

extern "C" bool fn_03268158(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0326819c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032681a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032681b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032681c0(void* p) { return false; }

extern "C" bool fn_032681c8(void* p) { return false; }

extern "C" bool fn_032681d0(void* p) { return true; }

extern "C" bool fn_032681d8(void* p) { return true; }

extern "C" bool fn_032681e0(void* p) { return false; }

extern "C" bool fn_032681e8(void* p) { return false; }

extern "C" bool fn_032681f0(void* p) { return true; }

extern "C" void* fn_032681fc(void*, void*) { return 0; }

extern "C" int fn_03268204(const void*) { return 0; }

extern "C" bool fn_0326820c(void* p) { return true; }

extern "C" void* fn_03268214(const void*) { return 0; }

extern "C" bool fn_0326821c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03268230(void*) {}

extern "C" void* fn_03268234(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326857c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486efc, data_10486f00, data_1029a85c, Token,
                            data_10485ed4, data_10486d3c, data_1029a83c, Token, data_10485ed0,
                            data_10486d38, data_1029a82c);

extern "C" bool fn_03268584(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

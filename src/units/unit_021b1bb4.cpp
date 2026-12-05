#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021b16d8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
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

extern "C" void* fn_021b1880(void* storage) {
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

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100401cc[];

extern "C" void* fn_021b18c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100401cc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b192c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b1980(void*, void*) { return true; }

extern "C" void fn_021b1a48(void*) {}

extern "C" unsigned data_104a9180;

extern "C" float data_104a9184;

extern "C" float data_104a9188;

extern "C" unsigned data_104a918c;

extern "C" const float data_100401c4;

extern "C" const float data_100401c8;

extern "C" void fn_021b1bb4() {
    data_104a9180 = 0;
    data_104a9184 = data_100401c4;
    data_104a9188 = data_100401c8;
    data_104a918c = 0x8004efu;
}

extern "C" bool fn_021b1bf4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b1c38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b1c44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b1c50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b1c5c(void*) { return false; }

extern "C" bool fn_021b1c64(void*) { return false; }

extern "C" bool fn_021b1c6c(void* p) { return true; }

extern "C" bool fn_021b1c74(void* p) { return false; }

extern "C" bool fn_021b1c7c(void* p) { return false; }

extern "C" bool fn_021b1c84(void*) { return true; }

extern "C" void fn_021b1c8c(void*) {}

extern "C" void* fn_021b1c90(void*, void*) { return 0; }

extern "C" int fn_021b1c98(const void*) { return 0; }

extern "C" bool fn_021b1ca0(void*, void*, void*) { return true; }

extern "C" void* fn_021b1ca8(const void*) { return 0; }

extern "C" bool fn_021b1cb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b1cc4(void*) {}

extern "C" void* fn_021b1cc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b1e60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488430, data_10488434, data_1004019c, Token,
                            data_10485ed4, data_10486d3c, data_1004018c, Token, data_10485ed0,
                            data_10486d38, data_1004017c);

extern "C" bool fn_021b1e68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

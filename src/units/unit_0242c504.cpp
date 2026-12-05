#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02139884(void*, const void*);

extern "C" unsigned char data_100b30e8[];

extern "C" void* fn_0242c1a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_02139884(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b30e8;
    return storage;
}

extern "C" void fn_02139970(void* object, unsigned flags);

extern "C" void fn_0242c204(void* object, unsigned flags) {
    teardown::destroy<fn_02139970, 0, 0>(object, flags);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0242cf98(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0242d06c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0242d080(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242d08c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242d098(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242d0a4(void*) { return false; }

extern "C" bool fn_0242d0ac(void*) { return false; }

extern "C" bool fn_0242d0b4(void* p) { return true; }

extern "C" bool fn_0242d0bc(void* p) { return false; }

extern "C" bool fn_0242d0c4(void* p) { return false; }

extern "C" bool fn_0242d0cc(void*) { return true; }

extern "C" void fn_0242d0d4(void*) {}

extern "C" void* fn_0242d0d8(void*, void*) { return 0; }

extern "C" int fn_0242d0e0(const void*) { return 0; }

extern "C" bool fn_0242d0e8(void*, void*, void*) { return true; }

extern "C" void* fn_0242d0f0(const void*) { return 0; }

extern "C" bool fn_0242d0f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242d10c(void*) {}

extern "C" void* fn_0242d110(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242d118(void*, const void*) { return true; }

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0242d120(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048acc4, data_1048acc8, data_100b2e54, Pointer,
                            data_10487bbc, data_10487bc0, data_100b2e44, Pointer, data_10485ed4,
                            data_10486d3c, data_100b2e34, Pointer, data_10485ed0, data_10486d38,
                            data_100b2e24);

extern "C" bool fn_0242d160(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

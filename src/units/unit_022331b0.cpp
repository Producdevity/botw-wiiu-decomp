#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02139884(void*, const void*);

extern "C" unsigned char data_1005d734[];

extern "C" void* fn_02232f60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_02139884(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005d734;
    return storage;
}

extern "C" void fn_02139970(void* object, unsigned flags);

extern "C" void fn_02232fc4(void* object, unsigned flags) {
    teardown::destroy<fn_02139970, 0, 0>(object, flags);
}

extern "C" void fn_022338dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_022338f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022338fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02233908(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02233914(void*) { return false; }

extern "C" bool fn_0223391c(void*) { return false; }

extern "C" bool fn_02233924(void* p) { return true; }

extern "C" bool fn_0223392c(void* p) { return false; }

extern "C" bool fn_02233934(void* p) { return false; }

extern "C" bool fn_0223393c(void*) { return true; }

extern "C" void fn_02233944(void*) {}

extern "C" void* fn_02233948(void*, void*) { return 0; }

extern "C" int fn_02233950(const void*) { return 0; }

extern "C" bool fn_02233958(void*, void*, void*) { return true; }

extern "C" void* fn_02233960(const void*) { return 0; }

extern "C" bool fn_02233968(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223397c(void*) {}

extern "C" void* fn_02233980(const void*, unsigned int) { return 0; }

extern "C" bool fn_02233988(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02233a64(BufferedSafeString* self, const SafeString* other) {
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

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02233b38(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488ee4, data_10488ee8, data_1005d530, Pointer,
                            data_10487bbc, data_10487bc0, data_1005d520, Pointer, data_10485ed4,
                            data_10486d3c, data_1005d4a8, Pointer, data_10485ed0, data_10486d38,
                            data_1005d498);

extern "C" bool fn_02233b78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

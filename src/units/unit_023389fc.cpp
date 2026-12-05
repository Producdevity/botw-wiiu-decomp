#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100880bc;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02334b30(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02337aa4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02334b30(storage, a);
    *(const void**)((char*)storage + 12) = &data_100880bc;
    void* member = (char*)storage + 64;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_02334c20(void* object, unsigned flags);

extern "C" void fn_02337b38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02334c20, 0, 0>(object, release_flags);
}

extern "C" bool fn_02337b8c(void* p) { return true; }

extern "C" void fn_02339128(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02339210(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023392e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023392f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023392fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02339308(void* p) { return false; }

extern "C" bool fn_02339310(void* p) { return false; }

extern "C" bool fn_02339318(void* p) { return true; }

extern "C" bool fn_02339320(void* p) { return false; }

extern "C" bool fn_02339328(void* p) { return false; }

extern "C" bool fn_02339330(void* p) { return true; }

extern "C" void* fn_0233933c(void*, void*) { return 0; }

extern "C" int fn_02339344(const void*) { return 0; }

extern "C" bool fn_0233934c(void* p) { return true; }

extern "C" void* fn_02339354(const void*) { return 0; }

extern "C" bool fn_0233935c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02339370(void*) {}

extern "C" void* fn_02339374(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233952c(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02339534(void* storage) {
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

extern "C" unsigned char data_10087efc[];

extern "C" void* fn_02339574() { return data_10087efc; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489ebc, data_10489ec0, data_10087e1c, Pointer,
                            data_10489eb8, data_10489eb4, data_10087e0c, Pointer, data_10485ed4,
                            data_10486d3c, data_10087d84, Pointer, data_10485ed0, data_10486d38,
                            data_10087d74);

extern "C" bool fn_02339580(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

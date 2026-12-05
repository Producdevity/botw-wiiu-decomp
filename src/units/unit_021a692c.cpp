#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021a5d04(void*) {}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021a5ddc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021a5eb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021a4568(void*, const void*);

extern "C" unsigned char data_1003e5b0[];

extern "C" void* fn_021a5ec4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_021a4568(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003e5b0;
    return storage;
}

extern "C" void fn_021a4620(void* object, unsigned flags);

extern "C" void fn_021a5f28(void* object, unsigned flags) {
    teardown::destroy<fn_021a4620, 0, 0>(object, flags);
}

extern "C" bool fn_021a696c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a6978(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a6984(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a6990(void*) { return false; }

extern "C" bool fn_021a6998(void*) { return false; }

extern "C" bool fn_021a69a0(void* p) { return true; }

extern "C" bool fn_021a69a8(void* p) { return false; }

extern "C" bool fn_021a69b0(void* p) { return false; }

extern "C" bool fn_021a69b8(void*) { return true; }

extern "C" void fn_021a69c0(void*) {}

extern "C" void* fn_021a69c4(void*, void*) { return 0; }

extern "C" int fn_021a69cc(const void*) { return 0; }

extern "C" bool fn_021a69d4(void*, void*, void*) { return true; }

extern "C" void* fn_021a69dc(const void*) { return 0; }

extern "C" bool fn_021a69e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a69f8(void*) {}

extern "C" void* fn_021a69fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a6a04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048839c, data_104883a0, data_1003e4b0, Pointer,
                            data_1048838c, data_10488390, data_1003e4a0, Pointer, data_10485ed4,
                            data_10486d3c, data_1003e490, Pointer, data_10485ed0, data_10486d38,
                            data_1003e480);

extern "C" bool fn_021a6a20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

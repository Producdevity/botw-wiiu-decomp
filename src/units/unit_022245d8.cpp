#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02224874(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0222495c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02224a80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02224a8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02224a98(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02224aa4(void* p) { return false; }

extern "C" bool fn_02224aac(void* p) { return false; }

extern "C" bool fn_02224ab4(void* p) { return true; }

extern "C" bool fn_02224abc(void* p) { return false; }

extern "C" bool fn_02224ac4(void* p) { return false; }

extern "C" bool fn_02224acc(void* p) { return true; }

extern "C" void* fn_02224ad8(void*, void*) { return 0; }

extern "C" int fn_02224ae0(const void*) { return 0; }

extern "C" bool fn_02224ae8(void* p) { return true; }

extern "C" void* fn_02224af0(const void*) { return 0; }

extern "C" bool fn_02224af8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02224b0c(void*) {}

extern "C" void* fn_02224b10(const void*, unsigned int) { return 0; }

extern "C" bool fn_02224b18(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488e2c, data_10488e30, data_1005a56c, Pointer,
                            data_10487c80, data_10487c84, data_1005a4f4, Pointer, data_10485ed4,
                            data_10486d3c, data_1005a4e4, Pointer, data_10485ed0, data_10486d38,
                            data_1005a4d4);

extern "C" bool fn_02224b20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023a3c14(void* object, unsigned flags);

extern "C" void fn_023a4858(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023a3c14, 0, 0>(object, release_flags);
}

extern "C" void fn_023a4aec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023a4bd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023a4ca8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a4cb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a4cc0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a4ccc(void* p) { return false; }

extern "C" bool fn_023a4cd4(void* p) { return false; }

extern "C" bool fn_023a4ce4(void* p) { return false; }

extern "C" bool fn_023a4cec(void* p) { return false; }

extern "C" bool fn_023a4cf4(void* p) { return true; }

extern "C" void* fn_023a4d00(void*, void*) { return 0; }

extern "C" int fn_023a4d08(const void*) { return 0; }

extern "C" bool fn_023a4d10(void* p) { return true; }

extern "C" void* fn_023a4d18(const void*) { return 0; }

extern "C" bool fn_023a4d20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a4d34(void*) {}

extern "C" void* fn_023a4d38(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a4d44(void*, const void*) { return true; }

extern "C" void fn_023a4d4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a4dc, data_1048a4e0, data_1009afa8, Pointer,
                            data_1048a4cc, data_1048a4d0, data_1009af98, Pointer, data_10485ed4,
                            data_10486d3c, data_1009af88, Pointer, data_10485ed0, data_10486d38,
                            data_1009af78);

extern "C" bool fn_023a4d60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

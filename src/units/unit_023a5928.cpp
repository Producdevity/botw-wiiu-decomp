#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_023a4e5c(void* p) { return (char*)p + 16; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023a4e64(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023a4f38(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023a500c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023a3c14(void* object, unsigned flags);

extern "C" void fn_023a5158(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023a3c14, 0, 0>(object, release_flags);
}

extern "C" void fn_023a5990(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_023a5a8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023a5b60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_023a5c48(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023a5d1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a5d28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a5d34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a5d40(void* p) { return false; }

extern "C" bool fn_023a5d48(void* p) { return false; }

extern "C" bool fn_023a5d58(void* p) { return false; }

extern "C" bool fn_023a5d60(void* p) { return false; }

extern "C" bool fn_023a5d68(void* p) { return true; }

extern "C" void* fn_023a5d74(void*, void*) { return 0; }

extern "C" int fn_023a5d7c(const void*) { return 0; }

extern "C" bool fn_023a5d84(void* p) { return true; }

extern "C" void* fn_023a5d8c(const void*) { return 0; }

extern "C" bool fn_023a5d94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a5da8(void*) {}

extern "C" void* fn_023a5dac(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a5f68(void*, const void*) { return true; }

extern "C" void fn_023a5f70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a4e4, data_1048a4e8, data_1009b1dc, Pointer,
                            data_1048a4cc, data_1048a4d0, data_1009b1cc, Pointer, data_10485ed4,
                            data_10486d3c, data_1009b1bc, Pointer, data_10485ed0, data_10486d38,
                            data_1009b1ac);

extern "C" bool fn_023a5f84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

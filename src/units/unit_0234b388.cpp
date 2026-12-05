#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234abd0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0234ac24(void* p) { return true; }

extern "C" void fn_0234b59c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0234b5b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0234b684(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0234b758(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0234b76c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234b778(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234b784(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234b790(void* p) { return false; }

extern "C" bool fn_0234b798(void* p) { return false; }

extern "C" bool fn_0234b7a0(void* p) { return true; }

extern "C" bool fn_0234b7a8(void* p) { return false; }

extern "C" bool fn_0234b7b0(void* p) { return false; }

extern "C" bool fn_0234b7b8(void* p) { return true; }

extern "C" void* fn_0234b7c4(void*, void*) { return 0; }

extern "C" int fn_0234b7cc(const void*) { return 0; }

extern "C" bool fn_0234b7d4(void* p) { return true; }

extern "C" void* fn_0234b7dc(const void*) { return 0; }

extern "C" bool fn_0234b7e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234b7f8(void*) {}

extern "C" void* fn_0234b7fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234b9b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fe4, data_10489fe8, data_1008bd24, Token,
                            data_10485ed4, data_10486d3c, data_1008bd14, Token, data_10485ed0,
                            data_10486d38, data_1008bd04);

extern "C" bool fn_0234b9bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

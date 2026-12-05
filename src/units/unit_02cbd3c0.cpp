#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02cba16c(const unsigned char*) { return false; }

extern "C" bool fn_02cba174(void* p) { return true; }

extern "C" void fn_02cbdd88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02cbdd9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02cbddb0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02cbde84(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02cbdf58(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02cbdf9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cbdfa8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cbdfb4(void* p) { return false; }

extern "C" bool fn_02cbdfbc(void* p) { return false; }

extern "C" bool fn_02cbdfc4(void* p) { return true; }

extern "C" bool fn_02cbdfcc(void* p) { return false; }

extern "C" bool fn_02cbdfd4(void* p) { return false; }

extern "C" bool fn_02cbdfdc(void* p) { return true; }

extern "C" void* fn_02cbdfe8(void*, void*) { return 0; }

extern "C" int fn_02cbdff0(const void*) { return 0; }

extern "C" bool fn_02cbdff8(void* p) { return true; }

extern "C" void* fn_02cbe000(const void*) { return 0; }

extern "C" bool fn_02cbe008(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cbe01c(void*) {}

extern "C" void* fn_02cbe020(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cbe1b8(void*, const void*) { return true; }

extern "C" bool fn_02cbe1d0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ffcc, data_1049106c, data_101d5548, Pointer,
                            data_10487fcc, data_10487fd0, data_101d54a0, Pointer, data_10485ed4,
                            data_10486d3c, data_101d5490, Pointer, data_10485ed0, data_10486d38,
                            data_101d5480);

extern "C" bool fn_02cbe1d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

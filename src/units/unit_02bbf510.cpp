#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02bbdddc(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" bool fn_02bbde98(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bbdeb0(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" bool fn_02bbe1a0(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02bbf790(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bbf864(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02bbf960(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02bbfa34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02bbfa48(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bbfa8c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bbfad0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bbfadc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bbfae8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bbfaf4(void* p) { return false; }

extern "C" bool fn_02bbfafc(void* p) { return false; }

extern "C" bool fn_02bbfb04(void* p) { return true; }

extern "C" bool fn_02bbfb0c(void* p) { return false; }

extern "C" bool fn_02bbfb14(void* p) { return false; }

extern "C" bool fn_02bbfb1c(void* p) { return true; }

extern "C" void* fn_02bbfb28(void*, void*) { return 0; }

extern "C" int fn_02bbfb30(const void*) { return 0; }

extern "C" bool fn_02bbfb38(void* p) { return true; }

extern "C" void* fn_02bbfb40(const void*) { return 0; }

extern "C" bool fn_02bbfb48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bbfb5c(void*) {}

extern "C" void* fn_02bbfb60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc0038(void*, const void*) { return true; }

extern "C" bool fn_02bc00e8(void* p) { return true; }

extern "C" bool fn_02bc00f0(void* p) { return true; }

extern "C" bool fn_02bc00f8(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc40, data_104905a4, data_101b75ac, Pointer,
                            data_1048fbf8, data_10490558, data_101b759c, Pointer, data_1048fbdc,
                            data_10490534, data_101b758c, Token, data_10485ed4, data_10486d3c,
                            data_101b7514, Token, data_10485ed0, data_10486d38, data_101b749c);

extern "C" bool fn_02bc0100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

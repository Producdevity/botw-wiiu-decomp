#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_021fb8e0(void* p) { return *((unsigned char*)p + 168); }

extern "C" const float data_100502e0;

extern "C" bool fn_021fb8e8(void* p) { return *(float*)((char*)p + 156) > data_100502e0; }

extern "C" void fn_021fb9b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021fbaa0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_021fbb74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fbb80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fbb8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fbb98(void* p) { return false; }

extern "C" bool fn_021fbba0(void* p) { return false; }

extern "C" bool fn_021fbba8(void* p) { return true; }

extern "C" bool fn_021fbbb0(void* p) { return false; }

extern "C" bool fn_021fbbb8(void* p) { return false; }

extern "C" bool fn_021fbbc0(void* p) { return true; }

extern "C" void* fn_021fbbcc(void*, void*) { return 0; }

extern "C" int fn_021fbbd4(const void*) { return 0; }

extern "C" bool fn_021fbbdc(void* p) { return true; }

extern "C" void* fn_021fbbe4(const void*) { return 0; }

extern "C" bool fn_021fbbec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fbc00(void*) {}

extern "C" void* fn_021fbc04(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fbc0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104889f8, data_104889fc, data_10050240, Pointer,
                            data_104889f0, data_104889f4, data_10050230, Pointer, data_10485ed4,
                            data_10486d3c, data_10050220, Pointer, data_10485ed0, data_10486d38,
                            data_10050210);

extern "C" bool fn_021fbc14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

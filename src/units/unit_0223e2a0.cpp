#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0223d510(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef void (*Action)(void*);

extern "C" unsigned fn_0223d524(void* p) {
    char* object = (char*)p + 52;
    void* const* vtable = *(void* const* const*)((char*)p + 56);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0223d564(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0223d638(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0223d70c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023ba32c(void* object, unsigned flags);

extern "C" void fn_0223d82c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023ba32c, 0, 0>(object, release_flags);
}

extern "C" bool fn_0223e314(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223e320(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0223e32c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223e338(void* p) { return false; }

extern "C" bool fn_0223e340(void* p) { return false; }

extern "C" bool fn_0223e348(void* p) { return true; }

extern "C" bool fn_0223e350(void* p) { return false; }

extern "C" bool fn_0223e358(void* p) { return false; }

extern "C" bool fn_0223e360(void* p) { return true; }

extern "C" void* fn_0223e36c(void*, void*) { return 0; }

extern "C" int fn_0223e374(const void*) { return 0; }

extern "C" bool fn_0223e37c(void* p) { return true; }

extern "C" void* fn_0223e384(const void*) { return 0; }

extern "C" bool fn_0223e38c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223e3a0(void*) {}

extern "C" void* fn_0223e3a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223e3ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488f78, data_10488f74, data_1005f250, Pointer,
                            data_10488f70, data_10488f6c, data_1005f200, Pointer, data_10485ed4,
                            data_10486d3c, data_1005f1f0, Pointer, data_10485ed0, data_10486d38,
                            data_1005f1e0);

extern "C" bool fn_0223e3b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

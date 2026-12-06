#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0232c30c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0232f964(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0232f978(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0232fa4c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0232fb20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0232fb34(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0232fb78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0232fb84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0232fb90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0232fb9c(void* p) { return false; }

extern "C" bool fn_0232fba4(void* p) { return false; }

extern "C" bool fn_0232fbac(void* p) { return true; }

extern "C" bool fn_0232fbb4(void* p) { return false; }

extern "C" bool fn_0232fbbc(void* p) { return false; }

extern "C" bool fn_0232fbc4(void* p) { return true; }

extern "C" void* fn_0232fbd0(void*, void*) { return 0; }

extern "C" int fn_0232fbd8(const void*) { return 0; }

extern "C" bool fn_0232fbe0(void* p) { return true; }

extern "C" void* fn_0232fbe8(const void*) { return 0; }

extern "C" bool fn_0232fbf0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0232fc04(void*) {}

extern "C" void* fn_0232fc08(const void*, unsigned int) { return 0; }

extern "C" bool fn_0232fda0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489e44, data_10489e40, data_10086b24, Pointer,
                            data_104881d4, data_104881d0, data_10086af4, Pointer, data_10485ed4,
                            data_10486d3c, data_10086ad4, Pointer, data_10485ed0, data_10486d38,
                            data_10086a5c);

extern "C" bool fn_0232fda8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

namespace {
struct Vtable {
    char unknown_0[0x1C];
    void (*method_1c)(void*);
};

struct VirtualValueSource {
    char unknown_0[0x44];
    int value_44;
    Vtable* vtable_48;
};
} // namespace

extern "C" void fn_037946f0(void* object, int value, int a, int b, int c, float scale);

extern "C" float data_10086b50;

extern "C" void fn_0232fea4(void* object) {
    static_cast<VirtualValueSource*>(object)->vtable_48->method_1c(
        &static_cast<VirtualValueSource*>(object)->value_44);
    fn_037946f0(object, static_cast<VirtualValueSource*>(object)->value_44, 1, 0, 0, data_10086b50);
}

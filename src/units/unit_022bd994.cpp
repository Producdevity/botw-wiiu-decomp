#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022bc3c8(const unsigned char*) { return false; }

extern "C" const float data_10073db0;

extern "C" float fn_022bc3d0(void* p) { return data_10073db0; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022bd9e8(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_022bda28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_022bdb10(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_022bdbe4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022bdc28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022bdc34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022bdc40(void* p) { return false; }

extern "C" bool fn_022bdc48(void* p) { return false; }

extern "C" bool fn_022bdc50(void* p) { return true; }

extern "C" bool fn_022bdc58(void* p) { return false; }

extern "C" bool fn_022bdc60(void* p) { return false; }

extern "C" bool fn_022bdc68(void* p) { return true; }

extern "C" void* fn_022bdc74(void*, void*) { return 0; }

extern "C" int fn_022bdc7c(const void*) { return 0; }

extern "C" bool fn_022bdc84(void* p) { return true; }

extern "C" void* fn_022bdc8c(const void*) { return 0; }

extern "C" bool fn_022bdc94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022bdca8(void*) {}

extern "C" void* fn_022bdcac(const void*, unsigned int) { return 0; }

extern "C" bool fn_022bde44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_104877e8, data_104877e4, data_10073fac, Pointer,
                               data_104877e0, data_104877dc, data_10073f7c, Pointer, data_10485ecc,
                               data_10487120, data_10073ec4);

extern "C" bool fn_022bdec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_022bdf80(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

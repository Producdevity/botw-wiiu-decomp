#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1008a0a4;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x18];
    unsigned char member_18[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02342dd0(void* object) {
    TypeRecord record;

    fn_0221da1c(object);
    record.base = &data_10263910;
    record.type = &data_1008a0a4;
    fn_030e9d18(object, static_cast<SubobjectOwner*>(object)->member_18, &record.type);
}

extern "C" void fn_02342e8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02342f74(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02343048(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02343054(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02343060(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234306c(void* p) { return false; }

extern "C" bool fn_02343074(void* p) { return false; }

extern "C" bool fn_0234307c(void* p) { return true; }

extern "C" bool fn_02343084(void* p) { return false; }

extern "C" bool fn_0234308c(void* p) { return false; }

extern "C" bool fn_02343094(void* p) { return true; }

extern "C" void* fn_023430a0(void*, void*) { return 0; }

extern "C" int fn_023430a8(const void*) { return 0; }

extern "C" bool fn_023430b0(void* p) { return true; }

extern "C" void* fn_023430b8(const void*) { return 0; }

extern "C" bool fn_023430c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023430d4(void*) {}

extern "C" void* fn_023430d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023430e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489f5c, data_10489f60, data_1008a088, Pointer,
                            data_10487c80, data_10487c84, data_1008a000, Pointer, data_10485ed4,
                            data_10486d3c, data_10089ff0, Pointer, data_10485ed0, data_10486d38,
                            data_10089fe0);

extern "C" bool fn_023430e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

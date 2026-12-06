#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct FlagGateTarget {
    char unknown_0[0xDD];
    unsigned char flag;
};
} // namespace

extern "C" void fn_023c536c(void*);

extern "C" void fn_023c72d8(void*);

extern "C" bool fn_02b628fc(void);

extern "C" void fn_023c5efc(void* object) {
    fn_023c72d8(object);
    if ((fn_02b628fc() != 0) || (static_cast<FlagGateTarget*>(object)->flag != 0)) {
        fn_023c536c(object);
    }
}

extern "C" void fn_023c6588(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_023c659c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023c65b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023c6684(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_023c676c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023c6778(void* p) { return false; }

extern "C" bool fn_023c6780(void* p) { return false; }

extern "C" bool fn_023c6788(void* p) { return true; }

extern "C" bool fn_023c6790(void* p) { return false; }

extern "C" bool fn_023c6798(void* p) { return false; }

extern "C" bool fn_023c67a0(void* p) { return true; }

extern "C" void* fn_023c67ac(void*, void*) { return 0; }

extern "C" int fn_023c67b4(const void*) { return 0; }

extern "C" bool fn_023c67bc(void* p) { return true; }

extern "C" void* fn_023c67c4(const void*) { return 0; }

extern "C" bool fn_023c67cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c67e0(void*) {}

extern "C" void* fn_023c67e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c67ec(void*, const void*) { return true; }

extern "C" bool fn_023c67f4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a70c, data_1048a710, data_100a172c, Pointer,
                            data_1048a704, data_1048a708, data_100a170c, Pointer, data_10485ed4,
                            data_10486d3c, data_100a1694, Pointer, data_10485ed0, data_10486d38,
                            data_100a1684);

extern "C" bool fn_023c6814(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

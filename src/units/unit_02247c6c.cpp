#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_030eb73c(void* object, unsigned flags);

struct Prefix_02247144 {
    unsigned char unknown_0[52];
};
struct Tail_02247144 {
    unsigned char unknown_00[24];
    unsigned char handle[12];
};
struct Opaque_02247144 : Prefix_02247144, Tail_02247144 {};
static inline void destroy_02247144(Opaque_02247144* object, unsigned flags) {
    if (object) {
        Tail_02247144& tail = *object;
        if (&tail)
            fn_0378da14(object->handle);
        fn_030eb73c(reinterpret_cast<unsigned char*>(object) + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02247144(void* object, unsigned flags) {
    destroy_02247144(static_cast<Opaque_02247144*>(object), flags);
}

extern "C" bool fn_022471a8(void* p) { return true; }

extern "C" void* fn_02247c44(void* p) { return (char*)p + 36; }

extern "C" bool fn_02247e94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02247ed8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02247f1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02247f28(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02247f34(void* p) { return false; }

extern "C" bool fn_02247f3c(void* p) { return false; }

extern "C" bool fn_02247f44(void* p) { return true; }

extern "C" bool fn_02247f4c(void* p) { return false; }

extern "C" bool fn_02247f54(void* p) { return false; }

extern "C" bool fn_02247f5c(void* p) { return true; }

extern "C" void* fn_02247f68(void*, void*) { return 0; }

extern "C" int fn_02247f70(const void*) { return 0; }

extern "C" bool fn_02247f78(void* p) { return true; }

extern "C" void* fn_02247f80(const void*) { return 0; }

extern "C" bool fn_02247f88(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02247f9c(void*) {}

extern "C" void* fn_02247fa0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02248478(void*, const void*) { return true; }

extern "C" void fn_02248480(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02248494(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02248568(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0224863c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fc0, data_10488fc4, data_1006064c, Token,
                            data_10485ed4, data_10486d3c, data_100605d4, Token, data_10485ed0,
                            data_10486d38, data_100605c4);

extern "C" bool fn_02248650(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02106f70(void* object, unsigned flags);

extern "C" void fn_02104dd4(void* object, unsigned flags) {
    teardown::destroy<fn_02106f70, 0, 0>(object, flags);
}

namespace {
struct VTable {
    char unknown_0[0x35C];
    void (*method_35c)(void*);
};

struct Owner {
    char unknown_0[0xE8];
    VTable* vtable;
};

struct OwnerFlagSetter {
    Owner* owner;
    char unknown_4[0x34];
    signed char flag;
};
} // namespace

extern "C" void fn_02105768(void* object) {
    OwnerFlagSetter* self = static_cast<OwnerFlagSetter*>(object);
    Owner* owner = self->owner;
    owner->vtable->method_35c(owner);
    self->flag = 1;
}

extern "C" void fn_02106048(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0210605c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02106070(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210607c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02106088(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02106094(void* p) { return false; }

extern "C" bool fn_0210609c(void* p) { return false; }

extern "C" bool fn_021060a4(void* p) { return true; }

extern "C" bool fn_021060ac(void* p) { return false; }

extern "C" bool fn_021060b4(void* p) { return false; }

extern "C" bool fn_021060bc(void* p) { return true; }

extern "C" void* fn_021060c8(void*, void*) { return 0; }

extern "C" int fn_021060d0(const void*) { return 0; }

extern "C" bool fn_021060d8(void* p) { return true; }

extern "C" void* fn_021060e0(const void*) { return 0; }

extern "C" bool fn_021060e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021060fc(void*) {}

extern "C" void* fn_02106100(const void*, unsigned int) { return 0; }

extern "C" bool fn_02106108(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02106110(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_021061e4(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048787c, data_10487880, data_100219c0, Pointer,
                            data_10487874, data_10487878, data_10021930, Pointer, data_10485ed4,
                            data_10486d3c, data_10021920, Pointer, data_10485ed0, data_10486d38,
                            data_10021910);

extern "C" bool fn_021062d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

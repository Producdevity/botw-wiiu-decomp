#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0294f828(void*, void*);

namespace {
struct DualEntryOwner {
    void* owner;
    char unknown_4[0xBC - 4];
    char entry_bc[8];
    int active_c4;
    char unknown_c8[0xD8 - 0xC8];
    char entry_d8[8];
    int active_e0;
};
} // namespace

extern "C" void fn_0220afc8(void* object) {
    DualEntryOwner* self = static_cast<DualEntryOwner*>(object);
    if (self->active_e0 != 0) {
        fn_0294f828(self->owner, self->entry_d8);
    }
    if (self->active_c4 != 0) {
        fn_0294f828(self->owner, self->entry_bc);
    }
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0220b868(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0220b93c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0220b950(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220b95c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220b968(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220b974(void* p) { return false; }

extern "C" bool fn_0220b97c(void* p) { return false; }

extern "C" bool fn_0220b984(void* p) { return true; }

extern "C" bool fn_0220b98c(void* p) { return false; }

extern "C" bool fn_0220b994(void* p) { return false; }

extern "C" bool fn_0220b99c(void* p) { return true; }

extern "C" void* fn_0220b9a8(void*, void*) { return 0; }

extern "C" int fn_0220b9b0(const void*) { return 0; }

extern "C" bool fn_0220b9b8(void* p) { return true; }

extern "C" void* fn_0220b9c0(const void*) { return 0; }

extern "C" bool fn_0220b9c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220b9dc(void*) {}

extern "C" void* fn_0220b9e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220b9e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10488b20, data_10488b24, data_10053970,
                                    Pointer, data_10488b28, data_10488b2c, data_10053a40, Pointer,
                                    data_10485ecc, data_10487120, data_10053870);

extern "C" bool fn_0220badc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

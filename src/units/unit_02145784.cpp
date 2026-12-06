#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02144ea4(void*, int);

extern "C" void fn_022502b0(void*);

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct OwnerEntryRecord {
    void* owner;
    char unknown_4[0xCC - 4];
    char entry[0x18];
    signed char flag_e4;
};
} // namespace

extern "C" void fn_02144f70(void* object) {
    OwnerEntryRecord* self = static_cast<OwnerEntryRecord*>(object);
    fn_022502b0(self);
    self->flag_e4 = 0;
    fn_0294f720(self->owner, 4, self->entry);
    fn_02144ea4(self, 1);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021458c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02145994(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_021459a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021459b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021459c0(void* p) { return false; }

extern "C" bool fn_021459c8(void* p) { return false; }

extern "C" bool fn_021459d0(void* p) { return true; }

extern "C" bool fn_021459d8(void* p) { return false; }

extern "C" bool fn_021459e0(void* p) { return false; }

extern "C" bool fn_021459e8(void* p) { return true; }

extern "C" void* fn_021459f4(void*, void*) { return 0; }

extern "C" int fn_021459fc(const void*) { return 0; }

extern "C" bool fn_02145a04(void* p) { return true; }

extern "C" void* fn_02145a0c(const void*) { return 0; }

extern "C" bool fn_02145a14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02145a28(void*) {}

extern "C" void* fn_02145a2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02145a34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487cb4, data_10487cb0, data_1002c474, Pointer,
                            data_10487cac, data_10487ca8, data_1002c43c, Pointer, data_10485ed4,
                            data_10486d3c, data_1002c42c, Pointer, data_10485ed0, data_10486d38,
                            data_1002c41c);

extern "C" bool fn_02145a3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

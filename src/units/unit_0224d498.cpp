#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0224c5b8(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0224c6c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_0224c714() { return 1; }

typedef unsigned char u8;

typedef int s32;

namespace {
struct FlagMaskSource {
    char unknown_0[0x1C];
    s32* bitIndex;
    char unknown_20[0x1C];
    u8* flagA;
    u8* flagB;
};
} // namespace

extern "C" s32 fn_0224c80c(void* object) {
    s32 mask = 1 << *static_cast<FlagMaskSource*>(object)->bitIndex;

    if (*static_cast<FlagMaskSource*>(object)->flagA != 0) {
        mask |= 8;
    } else if (*static_cast<FlagMaskSource*>(object)->flagB != 0) {
        mask |= 0x100;
    }
    return mask;
}

extern "C" void fn_0224d6f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0224d7dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0224d8b0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0224d8f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224d900(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224d90c(void* p) { return false; }

extern "C" bool fn_0224d914(void* p) { return false; }

extern "C" bool fn_0224d91c(void* p) { return true; }

extern "C" bool fn_0224d924(void* p) { return false; }

extern "C" bool fn_0224d92c(void* p) { return false; }

extern "C" bool fn_0224d934(void* p) { return true; }

extern "C" void* fn_0224d940(void*, void*) { return 0; }

extern "C" int fn_0224d948(const void*) { return 0; }

extern "C" bool fn_0224d950(void* p) { return true; }

extern "C" void* fn_0224d958(const void*) { return 0; }

extern "C" bool fn_0224d960(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224d974(void*) {}

extern "C" void* fn_0224d978(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224db10(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f3c, data_10488f40, data_10061040, Token,
                            data_10485ed4, data_10486d3c, data_10060fc8, Token, data_10485ed0,
                            data_10486d38, data_10060fb8);

extern "C" bool fn_0224db18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

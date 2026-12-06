#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
struct MemberLinkOwner {
    char unknown_0[4];
    char member_4[1];
    char unknown_5[0x18 - 5];
    char link[1];
};
} // namespace

extern "C" void fn_021add2c(void* object, int flags) {
    if (object != 0) {
        fn_0378c734(reinterpret_cast<ProcLink*>(static_cast<MemberLinkOwner*>(object)->link));
        fn_030eb73c(static_cast<MemberLinkOwner*>(object)->member_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_021add88(void* p) { return true; }

extern "C" void fn_021ae464(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021ae54c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_021ae620(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021ae664(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ae670(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ae67c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ae688(void* p) { return false; }

extern "C" bool fn_021ae690(void* p) { return false; }

extern "C" bool fn_021ae698(void* p) { return true; }

extern "C" bool fn_021ae6a0(void* p) { return false; }

extern "C" bool fn_021ae6a8(void* p) { return false; }

extern "C" bool fn_021ae6b0(void* p) { return true; }

extern "C" void* fn_021ae6bc(void*, void*) { return 0; }

extern "C" int fn_021ae6c4(const void*) { return 0; }

extern "C" bool fn_021ae6cc(void* p) { return true; }

extern "C" void* fn_021ae6d4(const void*) { return 0; }

extern "C" bool fn_021ae6dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ae6f0(void*) {}

extern "C" void* fn_021ae6f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ae88c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488404, data_10488408, data_1003f830, Token,
                            data_10485ed4, data_10486d3c, data_1003f7b8, Token, data_10485ed0,
                            data_10486d38, data_1003f7a8);

extern "C" bool fn_021ae894(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

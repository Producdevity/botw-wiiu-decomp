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
    char unknown_5[0x14 - 5];
    char link[1];
};
} // namespace

extern "C" void fn_021a043c(void* object, int flags) {
    if (object != 0) {
        fn_0378c734(reinterpret_cast<ProcLink*>(static_cast<MemberLinkOwner*>(object)->link));
        fn_030eb73c(static_cast<MemberLinkOwner*>(object)->member_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_021a0498(void* p) { return true; }

extern "C" void fn_021a0e08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021a0ef0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_021a0fc4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a1008(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a1014(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a1020(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a102c(void* p) { return false; }

extern "C" bool fn_021a1034(void* p) { return false; }

extern "C" bool fn_021a103c(void* p) { return true; }

extern "C" bool fn_021a1044(void* p) { return false; }

extern "C" bool fn_021a104c(void* p) { return false; }

extern "C" bool fn_021a1054(void* p) { return true; }

extern "C" void* fn_021a1060(void*, void*) { return 0; }

extern "C" int fn_021a1068(const void*) { return 0; }

extern "C" bool fn_021a1070(void* p) { return true; }

extern "C" void* fn_021a1078(const void*) { return 0; }

extern "C" bool fn_021a1080(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a1094(void*) {}

extern "C" void* fn_021a1098(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a1230(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488328, data_1048832c, data_1003d264, Token,
                            data_10485ed4, data_10486d3c, data_1003d1ec, Token, data_10485ed0,
                            data_10486d38, data_1003d1dc);

extern "C" bool fn_021a1238(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

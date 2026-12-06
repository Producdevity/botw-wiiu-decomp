#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b0d3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023b0d90(const unsigned char*) { return false; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
struct PairedSubobjectOwner {
    unsigned char unknown_0[4];
    unsigned char member_4[0x24];
    unsigned char member_28[1];
};
} // namespace

extern "C" void fn_023b0ebc(void* object, s32 flags) {
    if (object != 0) {
        fn_0378c734(
            reinterpret_cast<ProcLink*>(static_cast<PairedSubobjectOwner*>(object)->member_28));
        fn_030eb73c(static_cast<PairedSubobjectOwner*>(object)->member_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_023b0f18(void* p) { return true; }

extern "C" void fn_023b10b0(int a0, int a1, int a2, float f0) {}

extern "C" bool fn_023b19f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023b1a38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b1a44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b1a50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b1a5c(void* p) { return false; }

extern "C" bool fn_023b1a64(void* p) { return false; }

extern "C" bool fn_023b1a6c(void* p) { return true; }

extern "C" bool fn_023b1a74(void* p) { return false; }

extern "C" bool fn_023b1a7c(void* p) { return false; }

extern "C" bool fn_023b1a84(void* p) { return true; }

extern "C" void* fn_023b1a90(void*, void*) { return 0; }

extern "C" int fn_023b1a98(const void*) { return 0; }

extern "C" bool fn_023b1aa0(void* p) { return true; }

extern "C" void* fn_023b1aa8(const void*) { return 0; }

extern "C" bool fn_023b1ab0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b1ac4(void*) {}

extern "C" void* fn_023b1ac8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b1c60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a5e8, data_1048a5e4, data_1009dc80, Token,
                            data_10485ed4, data_10486d3c, data_1009dc70, Token, data_10485ed0,
                            data_10486d38, data_1009dc60);

extern "C" bool fn_023b1c68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

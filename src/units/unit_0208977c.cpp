#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b12214(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b12214((char*)object + 0x40, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02088d2c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02088d8c(void* p) { return true; }

extern "C" void fn_02b12dbc(void*);

namespace {
struct ResettableFlagOwner {
    char unknown_0[0xE4];
    unsigned char flag_e4;
};
} // namespace

extern "C" void fn_0208924c(void* object) {
    if (static_cast<ResettableFlagOwner*>(object)->flag_e4 != 0) {
        fn_02b12dbc((char*)object + 0x40);
        static_cast<ResettableFlagOwner*>(object)->flag_e4 = 0;
    }
}

extern "C" bool fn_020897f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02089834(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02089840(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0208984c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02089858(void* p) { return false; }

extern "C" bool fn_02089860(void* p) { return false; }

extern "C" bool fn_02089868(void* p) { return true; }

extern "C" bool fn_02089870(void* p) { return false; }

extern "C" bool fn_02089878(void* p) { return false; }

extern "C" bool fn_02089880(void* p) { return true; }

extern "C" void* fn_0208988c(void*, void*) { return 0; }

extern "C" int fn_02089894(const void*) { return 0; }

extern "C" bool fn_0208989c(void* p) { return true; }

extern "C" void* fn_020898a4(const void*) { return 0; }

extern "C" bool fn_020898ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020898c0(void*) {}

extern "C" void* fn_020898c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02089a5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104870e4, data_104870e0, data_10010908, Token,
                            data_10485ed4, data_10486d3c, data_100108f8, Token, data_10485ed0,
                            data_10486d38, data_100108e8);

extern "C" bool fn_02089a64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

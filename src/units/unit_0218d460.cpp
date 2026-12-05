#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x58));
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0218cae4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0218cb40(void* p) { return true; }

extern "C" bool fn_0218d688(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218d694(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218d6a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218d6ac(void* p) { return false; }

extern "C" bool fn_0218d6b4(void* p) { return false; }

extern "C" bool fn_0218d6bc(void* p) { return true; }

extern "C" bool fn_0218d6c4(void* p) { return false; }

extern "C" bool fn_0218d6cc(void* p) { return false; }

extern "C" bool fn_0218d6d4(void* p) { return true; }

extern "C" void* fn_0218d6e0(void*, void*) { return 0; }

extern "C" int fn_0218d6e8(const void*) { return 0; }

extern "C" bool fn_0218d6f0(void* p) { return true; }

extern "C" void* fn_0218d6f8(const void*) { return 0; }

extern "C" bool fn_0218d700(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218d714(void*) {}

extern "C" void* fn_0218d718(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218d720(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104881fc, data_10488200, data_1003a3b8, Token,
                            data_10485ed4, data_10486d3c, data_1003a3a8, Token, data_10485ed0,
                            data_10486d38, data_1003a398);

extern "C" bool fn_0218d728(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

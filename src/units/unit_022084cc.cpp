#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b13690(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b13690((char*)object + 0x34, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02208194(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02208520(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220852c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02208538(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02208544(void* p) { return false; }

extern "C" bool fn_0220854c(void* p) { return false; }

extern "C" bool fn_02208554(void* p) { return true; }

extern "C" bool fn_0220855c(void* p) { return false; }

extern "C" bool fn_02208564(void* p) { return false; }

extern "C" bool fn_0220856c(void* p) { return true; }

extern "C" void* fn_02208578(void*, void*) { return 0; }

extern "C" int fn_02208580(const void*) { return 0; }

extern "C" bool fn_02208588(void* p) { return true; }

extern "C" void* fn_02208590(const void*) { return 0; }

extern "C" bool fn_02208598(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022085ac(void*) {}

extern "C" void* fn_022085b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022085b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b04, data_10488b00, data_10053248, Token,
                            data_10485ed4, data_10486d3c, data_10053238, Token, data_10485ed0,
                            data_10486d38, data_10053228);

extern "C" bool fn_022085c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x4C, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_023224c0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02322520(void* p) { return true; }

extern "C" bool fn_02324c9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02324ce0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02324cec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02324cf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02324d04(void* p) { return false; }

extern "C" bool fn_02324d0c(void* p) { return false; }

extern "C" bool fn_02324d14(void* p) { return true; }

extern "C" bool fn_02324d1c(void* p) { return false; }

extern "C" bool fn_02324d24(void* p) { return false; }

extern "C" bool fn_02324d2c(void* p) { return true; }

extern "C" void* fn_02324d38(void*, void*) { return 0; }

extern "C" int fn_02324d40(const void*) { return 0; }

extern "C" bool fn_02324d48(void* p) { return true; }

extern "C" void* fn_02324d50(const void*) { return 0; }

extern "C" bool fn_02324d58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02324d6c(void*) {}

extern "C" void* fn_02324d70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02324f08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489e1c, data_10489e18, data_100860fc, Token,
                            data_10485ed4, data_10486d3c, data_100860ec, Token, data_10485ed0,
                            data_10486d38, data_100860dc);

extern "C" bool fn_02324f10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

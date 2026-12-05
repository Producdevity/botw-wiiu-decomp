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
        fn_02b61568((char*)object + 0x24, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_020cf58c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_020cf5ec(void* p) { return true; }

extern "C" bool fn_020cfc48(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_020cfc8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020cfc98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020cfca4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020cfcb0(void* p) { return false; }

extern "C" bool fn_020cfcb8(void* p) { return false; }

extern "C" bool fn_020cfcc0(void* p) { return true; }

extern "C" bool fn_020cfcc8(void* p) { return false; }

extern "C" bool fn_020cfcd0(void* p) { return false; }

extern "C" bool fn_020cfcd8(void* p) { return true; }

extern "C" void* fn_020cfce4(void*, void*) { return 0; }

extern "C" int fn_020cfcec(const void*) { return 0; }

extern "C" bool fn_020cfcf4(void* p) { return true; }

extern "C" void* fn_020cfcfc(const void*) { return 0; }

extern "C" bool fn_020cfd04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020cfd18(void*) {}

extern "C" void* fn_020cfd1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020cfeb4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487540, data_10487544, data_1001953c, Token,
                            data_10485ed4, data_10486d3c, data_1001952c, Token, data_10485ed0,
                            data_10486d38, data_1001951c);

extern "C" bool fn_020cfebc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

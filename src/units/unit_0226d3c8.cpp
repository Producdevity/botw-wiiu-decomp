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
        fn_02b12214((char*)object + 0x34, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0226cf70(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0226cfd0(void* p) { return true; }

extern "C" void fn_0226d2c0(float* values, float value) { values[53] = value; }

extern "C" bool fn_0226d3fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0226d440(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226d44c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226d458(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226d464(void* p) { return false; }

extern "C" bool fn_0226d46c(void* p) { return false; }

extern "C" bool fn_0226d474(void* p) { return true; }

extern "C" bool fn_0226d47c(void* p) { return false; }

extern "C" bool fn_0226d484(void* p) { return false; }

extern "C" bool fn_0226d48c(void* p) { return true; }

extern "C" void* fn_0226d498(void*, void*) { return 0; }

extern "C" int fn_0226d4a0(const void*) { return 0; }

extern "C" bool fn_0226d4a8(void* p) { return true; }

extern "C" void* fn_0226d4b0(const void*) { return 0; }

extern "C" bool fn_0226d4b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226d4cc(void*) {}

extern "C" void* fn_0226d4d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226d668(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489274, data_10489278, data_10067d28, Token,
                            data_10485ed4, data_10486d3c, data_10067d18, Token, data_10485ed0,
                            data_10486d38, data_10067d08);

extern "C" bool fn_0226d670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x8C), 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02244424(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02245a6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02245ab0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02245af4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02245b00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02245b0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02245b18(void* p) { return false; }

extern "C" bool fn_02245b20(void* p) { return false; }

extern "C" bool fn_02245b28(void* p) { return true; }

extern "C" bool fn_02245b30(void* p) { return false; }

extern "C" bool fn_02245b38(void* p) { return false; }

extern "C" bool fn_02245b40(void* p) { return true; }

extern "C" void* fn_02245b4c(void*, void*) { return 0; }

extern "C" int fn_02245b54(const void*) { return 0; }

extern "C" bool fn_02245b5c(void* p) { return true; }

extern "C" void* fn_02245b64(const void*) { return 0; }

extern "C" bool fn_02245b6c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02245b80(void*) {}

extern "C" void* fn_02245b84(const void*, unsigned int) { return 0; }

extern "C" bool fn_02245eac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fac, data_10488fa8, data_1005ffb8, Token,
                            data_10485ed4, data_10486d3c, data_1005ffa8, Token, data_10485ed0,
                            data_10486d38, data_1005ff98);

extern "C" bool fn_02245eb4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_02245f70(const float* values) {
    return values[0] != values[0] || values[1] != values[1] || values[2] != values[2] ||
           values[3] != values[3] || values[4] != values[4] || values[5] != values[5] ||
           values[6] != values[6] || values[7] != values[7] || values[8] != values[8];
}

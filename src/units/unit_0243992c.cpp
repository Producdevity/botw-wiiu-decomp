#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02438e64(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02438e6c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02b84ab8(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b84ab8((char*)object + 0x68, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02438fcc(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0243902c(void* p) { return true; }

extern "C" bool fn_024399a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024399e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024399f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024399fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02439a08(void* p) { return false; }

extern "C" bool fn_02439a10(void* p) { return false; }

extern "C" bool fn_02439a18(void* p) { return true; }

extern "C" bool fn_02439a20(void* p) { return false; }

extern "C" bool fn_02439a28(void* p) { return false; }

extern "C" bool fn_02439a30(void* p) { return true; }

extern "C" void* fn_02439a3c(void*, void*) { return 0; }

extern "C" int fn_02439a44(const void*) { return 0; }

extern "C" bool fn_02439a4c(void* p) { return true; }

extern "C" void* fn_02439a54(const void*) { return 0; }

extern "C" bool fn_02439a5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02439a70(void*) {}

extern "C" void* fn_02439a74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02439c0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487784, data_10487788, data_100b4d98, Token,
                            data_10485ed4, data_10486d3c, data_100b4d88, Token, data_10485ed0,
                            data_10486d38, data_100b4d78);

extern "C" bool fn_02439c14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

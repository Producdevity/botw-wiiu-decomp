#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02461038(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02b257f8(void* object, unsigned flags);

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b257f8((char*)object + 52, 2U);
        fn_02b61568((char*)object + 44, 2U);
        fn_030eb73c((char*)object + 4, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02461168(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_024611d4(void* p) { return true; }

extern "C" bool fn_02461a70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02461a7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02461a88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02461a94(void* p) { return false; }

extern "C" bool fn_02461a9c(void* p) { return false; }

extern "C" bool fn_02461aa4(void* p) { return true; }

extern "C" bool fn_02461aac(void* p) { return false; }

extern "C" bool fn_02461ab4(void* p) { return false; }

extern "C" bool fn_02461abc(void* p) { return true; }

extern "C" void* fn_02461ac8(void*, void*) { return 0; }

extern "C" int fn_02461ad0(const void*) { return 0; }

extern "C" bool fn_02461ad8(void* p) { return true; }

extern "C" void* fn_02461ae0(const void*) { return 0; }

extern "C" bool fn_02461ae8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02461afc(void*) {}

extern "C" void* fn_02461b00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02461b08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048afa8, data_1048afac, data_100bbec0, Token,
                            data_10485ed4, data_10486d3c, data_100bbeb0, Token, data_10485ed0,
                            data_10486d38, data_100bbea0);

extern "C" bool fn_02461b10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

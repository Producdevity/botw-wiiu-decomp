#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02443aa4(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02443aa4((char*)object + 0x30, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_022a3438(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_022a3af0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a3afc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a3b08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a3b14(void* p) { return false; }

extern "C" bool fn_022a3b1c(void* p) { return false; }

extern "C" bool fn_022a3b24(void* p) { return true; }

extern "C" bool fn_022a3b2c(void* p) { return false; }

extern "C" bool fn_022a3b34(void* p) { return false; }

extern "C" bool fn_022a3b3c(void* p) { return true; }

extern "C" void* fn_022a3b48(void*, void*) { return 0; }

extern "C" int fn_022a3b50(const void*) { return 0; }

extern "C" bool fn_022a3b58(void* p) { return true; }

extern "C" void* fn_022a3b60(const void*) { return 0; }

extern "C" bool fn_022a3b68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a3b7c(void*) {}

extern "C" void* fn_022a3b80(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a3b88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048962c, data_10489628, data_10070ea0, Token,
                            data_10485ed4, data_10486d3c, data_10070e90, Token, data_10485ed0,
                            data_10486d38, data_10070e80);

extern "C" bool fn_022a3bc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

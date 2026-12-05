#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x44, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_021196ec(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0211974c(void* p) { return true; }

extern "C" bool fn_0211b8cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211b8d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0211b8e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0211b8f0(void* p) { return false; }

extern "C" bool fn_0211b8f8(void* p) { return false; }

extern "C" bool fn_0211b900(void* p) { return true; }

extern "C" bool fn_0211b908(void* p) { return false; }

extern "C" bool fn_0211b910(void* p) { return false; }

extern "C" bool fn_0211b918(void* p) { return true; }

extern "C" void* fn_0211b924(void*, void*) { return 0; }

extern "C" int fn_0211b92c(const void*) { return 0; }

extern "C" bool fn_0211b934(void* p) { return true; }

extern "C" void* fn_0211b93c(const void*) { return 0; }

extern "C" bool fn_0211b944(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0211b958(void*) {}

extern "C" void* fn_0211b95c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211b964(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487a44, data_10487a40, data_10026330, Token,
                            data_10485ed4, data_10486d3c, data_10026320, Token, data_10485ed0,
                            data_10486d38, data_10026310);

extern "C" bool fn_0211b96c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

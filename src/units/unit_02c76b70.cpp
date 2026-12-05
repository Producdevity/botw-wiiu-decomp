#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c75a50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c75aa4(void* p) { return *((unsigned char*)p + 16); }

extern "C" bool fn_02c76d98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c76da4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c76db0(void* p) { return false; }

extern "C" bool fn_02c76db8(void* p) { return false; }

extern "C" bool fn_02c76dc0(void* p) { return true; }

extern "C" bool fn_02c76dc8(void* p) { return true; }

extern "C" bool fn_02c76dd0(void* p) { return false; }

extern "C" bool fn_02c76dd8(void* p) { return false; }

extern "C" bool fn_02c76de0(void* p) { return true; }

extern "C" void* fn_02c76dec(void*, void*) { return 0; }

extern "C" int fn_02c76df4(const void*) { return 0; }

extern "C" bool fn_02c76dfc(void* p) { return true; }

extern "C" void* fn_02c76e04(const void*) { return 0; }

extern "C" bool fn_02c76e0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c76e20(void*) {}

extern "C" void* fn_02c76e24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c76e2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048feac, data_10490f28, data_101cb530, Pointer,
                            data_1048999c, data_104899a0, data_101cb520, Pointer, data_10487130,
                            data_10487158, data_101cb500, Token, data_10485ed4, data_10486d3c,
                            data_101cb4f0, Token, data_10485ed0, data_10486d38, data_101cb4e0);

extern "C" bool fn_02c76e34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

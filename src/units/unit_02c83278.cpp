#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c82800(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c82854(const unsigned char*) { return false; }

extern "C" bool fn_02c82860(void* p) { return true; }

extern "C" bool fn_02c834f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c83500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8350c(void* p) { return false; }

extern "C" bool fn_02c83514(void* p) { return false; }

extern "C" bool fn_02c8351c(void* p) { return true; }

extern "C" bool fn_02c83524(void* p) { return true; }

extern "C" bool fn_02c8352c(void* p) { return false; }

extern "C" bool fn_02c83534(void* p) { return false; }

extern "C" bool fn_02c8353c(void* p) { return true; }

extern "C" void* fn_02c83548(void*, void*) { return 0; }

extern "C" int fn_02c83550(const void*) { return 0; }

extern "C" bool fn_02c83558(void* p) { return true; }

extern "C" void* fn_02c83560(const void*) { return 0; }

extern "C" bool fn_02c83568(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8357c(void*) {}

extern "C" void* fn_02c83580(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c83738(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fed0, data_10490f74, data_101cd180, Pointer,
                            data_1048999c, data_104899a0, data_101cd170, Pointer, data_10487130,
                            data_10487158, data_101cd150, Token, data_10485ed4, data_10486d3c,
                            data_101cd140, Token, data_10485ed0, data_10486d38, data_101cd130);

extern "C" bool fn_02c83740(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

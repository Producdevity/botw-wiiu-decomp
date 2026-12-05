#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_0240b610(const float* a, const float* b) {
    if (*a < *b)
        return -1;
    return *a > *b;
}

extern "C" void fn_0240ab54(void* context);

extern "C" void fn_0240c03c(void* context);

extern "C" void fn_0240c164(void* context) {
    __schedule_barrier();
    fn_0240ab54(context);
    fn_0240c03c(context);
}

extern "C" bool fn_0240c514(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240c520(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240c52c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240c538(void* p) { return false; }

extern "C" bool fn_0240c540(void* p) { return false; }

extern "C" bool fn_0240c548(void* p) { return true; }

extern "C" bool fn_0240c550(void* p) { return false; }

extern "C" bool fn_0240c558(void* p) { return false; }

extern "C" bool fn_0240c560(void* p) { return true; }

extern "C" void* fn_0240c56c(void*, void*) { return 0; }

extern "C" int fn_0240c574(const void*) { return 0; }

extern "C" bool fn_0240c57c(void* p) { return true; }

extern "C" void* fn_0240c584(const void*) { return 0; }

extern "C" bool fn_0240c58c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240c5a0(void*) {}

extern "C" void* fn_0240c5a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240c5ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aa64, data_1048aa68, data_100ac1a8, Token,
                            data_10485ed4, data_10486d3c, data_100ac198, Token, data_10485ed0,
                            data_10486d38, data_100ac188);

extern "C" bool fn_0240c5b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

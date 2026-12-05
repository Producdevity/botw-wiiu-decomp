#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02142940(void* p) { return true; }

extern "C" bool fn_02143938(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0214397c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_021439c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021439cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021439d8(void* p) { return false; }

extern "C" bool fn_021439e0(void* p) { return false; }

extern "C" bool fn_021439e8(void* p) { return true; }

extern "C" bool fn_021439f0(void* p) { return false; }

extern "C" bool fn_021439f8(void* p) { return false; }

extern "C" bool fn_02143a00(void* p) { return true; }

extern "C" void* fn_02143a0c(void*, void*) { return 0; }

extern "C" int fn_02143a14(const void*) { return 0; }

extern "C" bool fn_02143a1c(void* p) { return true; }

extern "C" void* fn_02143a24(const void*) { return 0; }

extern "C" bool fn_02143a2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02143a40(void*) {}

extern "C" void* fn_02143a44(const void*, unsigned int) { return 0; }

extern "C" bool fn_02143d6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487c7c, data_10487c78, data_1002be60, Pointer,
                            data_10487388, data_10487384, data_1002be50, Pointer, data_10487130,
                            data_10487158, data_1002be40, Token, data_10485ed4, data_10486d3c,
                            data_1002be30, Token, data_10485ed0, data_10486d38, data_1002be20);

extern "C" bool fn_02143d74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

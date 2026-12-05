#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0237aebc(void* object, unsigned flags);

extern "C" void fn_0237f568(void* object, unsigned flags) {
    teardown::destroy<fn_0237aebc, 0, 0>(object, flags);
}

extern "C" bool fn_02380b30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02380b3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02380b48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02380b54(void* p) { return false; }

extern "C" bool fn_02380b5c(void* p) { return false; }

extern "C" bool fn_02380b64(void* p) { return true; }

extern "C" bool fn_02380b6c(void* p) { return false; }

extern "C" bool fn_02380b74(void* p) { return false; }

extern "C" bool fn_02380b7c(void* p) { return true; }

extern "C" void* fn_02380b88(void*, void*) { return 0; }

extern "C" int fn_02380b90(const void*) { return 0; }

extern "C" bool fn_02380b98(void* p) { return true; }

extern "C" void* fn_02380ba0(const void*) { return 0; }

extern "C" bool fn_02380ba8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02380bbc(void*) {}

extern "C" void* fn_02380bc0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02380bc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a2a4, data_1048a2a0, data_10094084, Pointer,
                            data_1048a274, data_1048a270, data_10094074, Pointer, data_10485ed4,
                            data_10486d3c, data_10094064, Pointer, data_10485ed0, data_10486d38,
                            data_10094054);

extern "C" bool fn_02380bd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0224dd18(void* object, unsigned flags);

extern "C" void fn_02075e30(void* object, unsigned flags) {
    teardown::destroy<fn_0224dd18, 0, 0>(object, flags);
}

extern "C" unsigned data_1049b5b0;

extern "C" float data_1049b5b4;

extern "C" float data_1049b5b8;

extern "C" unsigned data_1049b5bc;

extern "C" const float data_1000cb14;

extern "C" const float data_1000cb18;

extern "C" void fn_02075f44() {
    data_1049b5b0 = 0;
    data_1049b5b4 = data_1000cb14;
    data_1049b5b8 = data_1000cb18;
    data_1049b5bc = 0x8004efu;
}

extern "C" bool fn_02075f84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02075f90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02075f9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02075fa8(void*) { return false; }

extern "C" bool fn_02075fb0(void*) { return false; }

extern "C" bool fn_02075fb8(void*) { return true; }

extern "C" bool fn_02075fc0(void*) { return false; }

extern "C" bool fn_02075fc8(void*) { return true; }

extern "C" void* fn_02075fd4(void*, void*) { return 0; }

extern "C" int fn_02075fdc(const void*) { return 0; }

extern "C" bool fn_02075fe4(void*) { return true; }

extern "C" void* fn_02075fec(const void*) { return 0; }

extern "C" bool fn_02075ff4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02076008(void*) {}

extern "C" void* fn_0207600c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02076014(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486ea4, data_10486ea8, data_1000cb04, Pointer,
                            data_10486e9c, data_10486ea0, data_1000caf4, Pointer, data_10485ed4,
                            data_10486d3c, data_1000cae4, Pointer, data_10485ed0, data_10486d38,
                            data_1000cad4);

extern "C" bool fn_0207601c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

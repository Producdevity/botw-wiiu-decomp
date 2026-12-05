#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100af198[];

extern "C" void* fn_0241ac74(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100af198;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241acd8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0241ad2c(void*, void*) { return true; }

extern "C" void fn_0241ad44(void*) {}

extern "C" unsigned data_104c6018;

extern "C" float data_104c601c;

extern "C" float data_104c6020;

extern "C" unsigned data_104c6024;

extern "C" const float data_100af190;

extern "C" const float data_100af194;

extern "C" void fn_0241ad4c() {
    data_104c6018 = 0;
    data_104c601c = data_100af190;
    data_104c6020 = data_100af194;
    data_104c6024 = 0x8004efu;
}

extern "C" bool fn_0241ad8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241ad98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241ada4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241adb0(void*) { return false; }

extern "C" bool fn_0241adb8(void*) { return false; }

extern "C" bool fn_0241adc0(void* p) { return true; }

extern "C" bool fn_0241adc8(void* p) { return false; }

extern "C" bool fn_0241add0(void* p) { return false; }

extern "C" bool fn_0241add8(void*) { return true; }

extern "C" void fn_0241ade0(void*) {}

extern "C" void* fn_0241ade4(void*, void*) { return 0; }

extern "C" int fn_0241adec(const void*) { return 0; }

extern "C" bool fn_0241adf4(void*, void*, void*) { return true; }

extern "C" void* fn_0241adfc(const void*) { return 0; }

extern "C" bool fn_0241ae04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241ae18(void*) {}

extern "C" void* fn_0241ae1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241ae24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab44, data_1048ab48, data_100af180, Token,
                            data_10485ed4, data_10486d3c, data_100af170, Token, data_10485ed0,
                            data_10486d38, data_100af160);

extern "C" bool fn_0241ae2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_1005a1b0[];

extern "C" void* fn_02223658(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023fe8ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005a1b0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022236bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02223710(void*, void*) { return true; }

extern "C" unsigned data_104adc3c;

extern "C" float data_104adc40;

extern "C" float data_104adc44;

extern "C" unsigned data_104adc48;

extern "C" const float data_1005a1a8;

extern "C" const float data_1005a1ac;

extern "C" void fn_02223728() {
    data_104adc3c = 0;
    data_104adc40 = data_1005a1a8;
    data_104adc44 = data_1005a1ac;
    data_104adc48 = 0x8004efu;
}

extern "C" bool fn_02223768(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02223774(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02223780(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0222378c(void*) { return false; }

extern "C" bool fn_02223794(void*) { return false; }

extern "C" bool fn_0222379c(void* p) { return true; }

extern "C" bool fn_022237a4(void* p) { return false; }

extern "C" bool fn_022237ac(void* p) { return false; }

extern "C" bool fn_022237b4(void*) { return true; }

extern "C" void fn_022237bc(void*) {}

extern "C" void* fn_022237c0(void*, void*) { return 0; }

extern "C" int fn_022237c8(const void*) { return 0; }

extern "C" bool fn_022237d0(void*, void*, void*) { return true; }

extern "C" void* fn_022237d8(const void*) { return 0; }

extern "C" bool fn_022237e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022237f4(void*) {}

extern "C" void* fn_022237f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02223800(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488dfc, data_10488e00, data_1005a198, Pointer,
                            data_10487388, data_10487384, data_1005a188, Pointer, data_10487130,
                            data_10487158, data_1005a178, Token, data_10485ed4, data_10486d3c,
                            data_1005a168, Token, data_10485ed0, data_10486d38, data_1005a158);

extern "C" bool fn_02223808(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

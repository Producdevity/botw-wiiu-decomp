#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10041a54[];

extern "C" void* fn_021b97d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10041a54;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b9838(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b988c(void*, void*) { return true; }

extern "C" void fn_021b9904(void*) {}

extern "C" unsigned data_104a9604;

extern "C" float data_104a9608;

extern "C" float data_104a960c;

extern "C" unsigned data_104a9610;

extern "C" const float data_10041a4c;

extern "C" const float data_10041a50;

extern "C" void fn_021b990c() {
    data_104a9604 = 0;
    data_104a9608 = data_10041a4c;
    data_104a960c = data_10041a50;
    data_104a9610 = 0x8004efu;
}

extern "C" bool fn_021b994c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b9958(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b9964(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b9970(void*) { return false; }

extern "C" bool fn_021b9978(void*) { return false; }

extern "C" bool fn_021b9980(void* p) { return true; }

extern "C" bool fn_021b9988(void* p) { return false; }

extern "C" bool fn_021b9990(void* p) { return false; }

extern "C" bool fn_021b9998(void*) { return true; }

extern "C" void fn_021b99a0(void*) {}

extern "C" void* fn_021b99a4(void*, void*) { return 0; }

extern "C" int fn_021b99ac(const void*) { return 0; }

extern "C" bool fn_021b99b4(void*, void*, void*) { return true; }

extern "C" void* fn_021b99bc(const void*) { return 0; }

extern "C" bool fn_021b99c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b99d8(void*) {}

extern "C" void* fn_021b99dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b99e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884c4, data_104884c8, data_10041a3c, Token,
                            data_10485ed4, data_10486d3c, data_10041a2c, Token, data_10485ed0,
                            data_10486d38, data_10041a1c);

extern "C" bool fn_021b99ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

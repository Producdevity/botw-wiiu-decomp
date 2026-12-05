#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000e050[];

extern "C" void* fn_0207bb5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000e050;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207bbc8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207bc1c(void*, void*) { return true; }

extern "C" void fn_0207bdfc(void*) {}

extern "C" unsigned data_1049b958;

extern "C" float data_1049b95c;

extern "C" float data_1049b960;

extern "C" unsigned data_1049b964;

extern "C" const float data_1000e048;

extern "C" const float data_1000e04c;

extern "C" void fn_0207be04() {
    data_1049b958 = 0;
    data_1049b95c = data_1000e048;
    data_1049b960 = data_1000e04c;
    data_1049b964 = 0x8004efu;
}

extern "C" bool fn_0207be44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207be50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207be5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207be68(void*) { return false; }

extern "C" bool fn_0207be70(void*) { return false; }

extern "C" bool fn_0207be78(void*) { return true; }

extern "C" bool fn_0207be80(void*) { return false; }

extern "C" bool fn_0207be88(void*) { return false; }

extern "C" bool fn_0207be90(void*) { return true; }

extern "C" void fn_0207be98(void*) {}

extern "C" void* fn_0207be9c(void*, void*) { return 0; }

extern "C" int fn_0207bea4(const void*) { return 0; }

extern "C" bool fn_0207beac(void*, void*, void*) { return true; }

extern "C" void* fn_0207beb4(const void*) { return 0; }

extern "C" bool fn_0207bebc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207bed0(void*) {}

extern "C" void* fn_0207bed4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207bedc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f84, data_10486f88, data_1000e008, Token,
                            data_10485ed4, data_10486d3c, data_1000dff8, Token, data_10485ed0,
                            data_10486d38, data_1000dfe8);

extern "C" bool fn_0207bee4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

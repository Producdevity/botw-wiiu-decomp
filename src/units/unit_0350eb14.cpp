#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102d3f30[];

extern "C" const float data_102d3f00;

extern "C" void* fn_0350e8c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102d3f30;
    *(float*)((char*)storage + 16) = data_102d3f00;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0350e934(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0350e988(void* p) { return true; }

extern "C" float data_102d3f04;

extern "C" void fn_0350e990(void* object) { *(float*)((char*)object + 16) = data_102d3f04; }

extern "C" unsigned data_10555b28;

extern "C" float data_10555b2c;

extern "C" float data_10555b30;

extern "C" unsigned data_10555b34;

extern "C" const float data_102d3f28;

extern "C" const float data_102d3f2c;

extern "C" void fn_0350eb14() {
    data_10555b28 = 0;
    data_10555b2c = data_102d3f28;
    data_10555b30 = data_102d3f2c;
    data_10555b34 = 0x8004efu;
}

extern "C" bool fn_0350eb54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350eb60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350eb6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350eb78(void* p) { return false; }

extern "C" bool fn_0350eb80(void* p) { return false; }

extern "C" bool fn_0350eb88(void* p) { return true; }

extern "C" bool fn_0350eb90(void* p) { return false; }

extern "C" bool fn_0350eb98(void* p) { return false; }

extern "C" bool fn_0350eba0(void* p) { return true; }

extern "C" void* fn_0350ebac(void*, void*) { return 0; }

extern "C" int fn_0350ebb4(const void*) { return 0; }

extern "C" bool fn_0350ebbc(void* p) { return true; }

extern "C" void* fn_0350ebc4(const void*) { return 0; }

extern "C" bool fn_0350ebcc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0350ebe0(void*) {}

extern "C" void* fn_0350ebe4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350ebec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049012c, data_104940dc, data_102d3ef0, Token,
                            data_10485ed4, data_10486d3c, data_102d3ee0, Token, data_10485ed0,
                            data_10486d38, data_102d3ed0);

extern "C" bool fn_0350ebf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

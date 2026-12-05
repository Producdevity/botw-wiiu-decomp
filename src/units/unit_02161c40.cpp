#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100323bc[];

extern "C" void* fn_02161b60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100323bc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02161bc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02161c34(void*, void*) { return true; }

extern "C" unsigned data_104a31fc;

extern "C" float data_104a3200;

extern "C" float data_104a3204;

extern "C" unsigned data_104a3208;

extern "C" const float data_100323b4;

extern "C" const float data_100323b8;

extern "C" void fn_02161c40() {
    data_104a31fc = 0;
    data_104a3200 = data_100323b4;
    data_104a3204 = data_100323b8;
    data_104a3208 = 0x8004efu;
}

extern "C" bool fn_02161c80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02161c8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02161c98(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02161ca4(void*) { return false; }

extern "C" bool fn_02161cac(void*) { return false; }

extern "C" void fn_02161cb8(void*) {}

extern "C" bool fn_02161cbc(void* p) { return false; }

extern "C" bool fn_02161cc4(void* p) { return false; }

extern "C" bool fn_02161ccc(void*) { return true; }

extern "C" void fn_02161cd4(void*) {}

extern "C" void* fn_02161cd8(void*, void*) { return 0; }

extern "C" int fn_02161ce0(const void*) { return 0; }

extern "C" bool fn_02161ce8(void*, void*, void*) { return true; }

extern "C" void* fn_02161cf0(const void*) { return 0; }

extern "C" bool fn_02161cf8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02161d0c(void*) {}

extern "C" void* fn_02161d10(const void*, unsigned int) { return 0; }

extern "C" bool fn_02161d1c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f00, data_10487f04, data_100323a4, Token,
                            data_10485ed4, data_10486d3c, data_10032394, Token, data_10485ed0,
                            data_10486d38, data_10032384);

extern "C" bool fn_02161d24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

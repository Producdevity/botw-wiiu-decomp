#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b7bfc[];

extern "C" void* fn_02449f74(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b7bfc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02449fd8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244a02c(void* p) { return true; }

extern "C" bool fn_0244a034(void*, void*) { return true; }

extern "C" unsigned data_104c7b84;

extern "C" float data_104c7b88;

extern "C" float data_104c7b8c;

extern "C" unsigned data_104c7b90;

extern "C" const float data_100b7bf4;

extern "C" const float data_100b7bf8;

extern "C" void fn_0244a040() {
    data_104c7b84 = 0;
    data_104c7b88 = data_100b7bf4;
    data_104c7b8c = data_100b7bf8;
    data_104c7b90 = 0x8004efu;
}

extern "C" bool fn_0244a080(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244a08c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244a098(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244a0a4(void*) { return false; }

extern "C" bool fn_0244a0ac(void*) { return false; }

extern "C" void fn_0244a0b8(void*) {}

extern "C" bool fn_0244a0bc(void* p) { return false; }

extern "C" bool fn_0244a0c4(void* p) { return false; }

extern "C" bool fn_0244a0cc(void*) { return true; }

extern "C" void fn_0244a0d4(void*) {}

extern "C" void* fn_0244a0d8(void*, void*) { return 0; }

extern "C" int fn_0244a0e0(const void*) { return 0; }

extern "C" bool fn_0244a0e8(void*, void*, void*) { return true; }

extern "C" void* fn_0244a0f0(const void*) { return 0; }

extern "C" bool fn_0244a0f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244a10c(void*) {}

extern "C" void* fn_0244a110(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244a11c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae2c, data_1048ae30, data_100b7be4, Token,
                            data_10485ed4, data_10486d3c, data_100b7bd4, Token, data_10485ed0,
                            data_10486d38, data_100b7bc4);

extern "C" bool fn_0244a124(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

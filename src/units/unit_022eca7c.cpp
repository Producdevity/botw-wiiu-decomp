#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221279c(void*, const void*);

extern "C" unsigned char data_1007ad28[];

extern "C" void* fn_022ec930(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_0221279c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007ad28;
    return storage;
}

extern "C" void fn_02212800(void* object, unsigned flags);

extern "C" void fn_022ec994(void* object, unsigned flags) {
    teardown::destroy<fn_02212800, 0, 0>(object, flags);
}

extern "C" unsigned data_104b56cc;

extern "C" float data_104b56d0;

extern "C" float data_104b56d4;

extern "C" unsigned data_104b56d8;

extern "C" const float data_1007ad20;

extern "C" const float data_1007ad24;

extern "C" void fn_022eca7c() {
    data_104b56cc = 0;
    data_104b56d0 = data_1007ad20;
    data_104b56d4 = data_1007ad24;
    data_104b56d8 = 0x8004efu;
}

extern "C" bool fn_022ecabc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ecac8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ecad4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ecae0(void*) { return false; }

extern "C" bool fn_022ecae8(void*) { return false; }

extern "C" bool fn_022ecaf0(void* p) { return true; }

extern "C" bool fn_022ecaf8(void* p) { return false; }

extern "C" bool fn_022ecb00(void* p) { return false; }

extern "C" bool fn_022ecb08(void*) { return true; }

extern "C" void fn_022ecb10(void*) {}

extern "C" void* fn_022ecb14(void*, void*) { return 0; }

extern "C" int fn_022ecb1c(const void*) { return 0; }

extern "C" bool fn_022ecb24(void*, void*, void*) { return true; }

extern "C" void* fn_022ecb2c(const void*) { return 0; }

extern "C" bool fn_022ecb34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ecb48(void*) {}

extern "C" void* fn_022ecb4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ecb54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104899ec, data_104899f0, data_1007ad10, Pointer,
                            data_10488c10, data_10488c14, data_1007ad00, Pointer, data_10488c08,
                            data_10488c0c, data_1007acf0, Token, data_10485ed4, data_10486d3c,
                            data_1007ace0, Token, data_10485ed0, data_10486d38, data_1007acd0);

extern "C" bool fn_022ecb5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

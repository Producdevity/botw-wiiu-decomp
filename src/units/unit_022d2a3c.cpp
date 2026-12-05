#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10077990[];

extern "C" void* fn_022d28cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10077990;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022d2930(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022d2984(void*, void*) { return true; }

extern "C" void fn_022d2a34(void*) {}

extern "C" bool fn_022d2c64(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_022d2c70(void*) { return false; }

extern "C" bool fn_022d2c78(void*) { return false; }

extern "C" bool fn_022d2c80(void* p) { return true; }

extern "C" bool fn_022d2c88(void* p) { return false; }

extern "C" bool fn_022d2c90(void* p) { return false; }

extern "C" bool fn_022d2c98(void*) { return true; }

extern "C" void fn_022d2ca0(void*) {}

extern "C" void* fn_022d2ca4(void*, void*) { return 0; }

extern "C" int fn_022d2cac(const void*) { return 0; }

extern "C" bool fn_022d2cb4(void*, void*, void*) { return true; }

extern "C" void* fn_022d2cbc(const void*) { return 0; }

extern "C" bool fn_022d2cc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022d2cd8(void*) {}

extern "C" void* fn_022d2cdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022d2ce4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898e4, data_104898e8, data_1007795c, Token,
                            data_10485ed4, data_10486d3c, data_1007794c, Token, data_10485ed0,
                            data_10486d38, data_1007793c);

extern "C" bool fn_022d2cec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

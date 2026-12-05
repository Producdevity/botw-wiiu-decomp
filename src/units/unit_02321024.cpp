#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02320f64(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10085bc4[];

extern "C" void* fn_02320f6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10085bc4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02320fd0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02321238(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02321244(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02321250(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0232125c(void*) { return false; }

extern "C" bool fn_02321264(void*) { return false; }

extern "C" bool fn_0232126c(void*, void*) { return true; }

extern "C" void fn_02321278(void*) {}

extern "C" bool fn_02321280(void* p) { return false; }

extern "C" bool fn_02321288(void* p) { return false; }

extern "C" bool fn_02321290(void*) { return true; }

extern "C" void fn_02321298(void*) {}

extern "C" void* fn_0232129c(void*, void*) { return 0; }

extern "C" int fn_023212a4(const void*) { return 0; }

extern "C" bool fn_023212ac(void*, void*, void*) { return true; }

extern "C" void* fn_023212b4(const void*) { return 0; }

extern "C" bool fn_023212bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023212d0(void*) {}

extern "C" void* fn_023212d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023212e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489df8, data_10489dfc, data_10085ba0, Token,
                            data_10485ed4, data_10486d3c, data_10085b90, Token, data_10485ed0,
                            data_10486d38, data_10085b80);

extern "C" bool fn_023212e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

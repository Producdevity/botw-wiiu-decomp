#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008483c[];

extern "C" void* fn_0231af50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008483c;
    *(unsigned char*)((char*)storage + 16) = 0;
    *(unsigned char*)((char*)storage + 17) = 0;
    *(unsigned*)((char*)storage + 20) = -1;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231afc8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231b764(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231b770(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231b77c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231b788(void*) { return false; }

extern "C" bool fn_0231b790(void*) { return false; }

extern "C" bool fn_0231b798(void* p) { return true; }

extern "C" bool fn_0231b7a0(void*, void*) { return true; }

extern "C" void fn_0231b7a8(void*) {}

extern "C" bool fn_0231b7b0(void* p) { return false; }

extern "C" bool fn_0231b7b8(void* p) { return false; }

extern "C" bool fn_0231b7c0(void*) { return true; }

extern "C" void fn_0231b7c8(void*) {}

extern "C" void* fn_0231b7cc(void*, void*) { return 0; }

extern "C" int fn_0231b7d4(const void*) { return 0; }

extern "C" bool fn_0231b7dc(void*, void*, void*) { return true; }

extern "C" void* fn_0231b7e4(const void*) { return 0; }

extern "C" bool fn_0231b7ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231b800(void*) {}

extern "C" void* fn_0231b804(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231b80c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d80, data_10489d84, data_100847c4, Token,
                            data_10485ed4, data_10486d3c, data_100847b4, Token, data_10485ed0,
                            data_10486d38, data_100847a4);

extern "C" bool fn_0231b814(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

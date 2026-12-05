#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100af2dc[];

extern "C" void* fn_0241aee8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100af2dc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241af54(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0241afa8(void*, void*) { return true; }

extern "C" void fn_0241b030(void*) {}

extern "C" unsigned data_104c6028;

extern "C" float data_104c602c;

extern "C" float data_104c6030;

extern "C" unsigned data_104c6034;

extern "C" const float data_100af2d4;

extern "C" const float data_100af2d8;

extern "C" void fn_0241b19c() {
    data_104c6028 = 0;
    data_104c602c = data_100af2d4;
    data_104c6030 = data_100af2d8;
    data_104c6034 = 0x8004efu;
}

extern "C" bool fn_0241b1dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0241b220(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241b22c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241b238(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241b244(void*) { return false; }

extern "C" bool fn_0241b24c(void*) { return false; }

extern "C" bool fn_0241b254(void* p) { return true; }

extern "C" bool fn_0241b25c(void* p) { return false; }

extern "C" bool fn_0241b264(void* p) { return false; }

extern "C" bool fn_0241b26c(void*) { return true; }

extern "C" void fn_0241b274(void*) {}

extern "C" void* fn_0241b278(void*, void*) { return 0; }

extern "C" int fn_0241b280(const void*) { return 0; }

extern "C" bool fn_0241b288(void*, void*, void*) { return true; }

extern "C" void* fn_0241b290(const void*) { return 0; }

extern "C" bool fn_0241b298(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241b2ac(void*) {}

extern "C" void* fn_0241b2b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241b448(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab4c, data_1048ab50, data_100af2b8, Token,
                            data_10485ed4, data_10486d3c, data_100af2a8, Token, data_10485ed0,
                            data_10486d38, data_100af298);

extern "C" bool fn_0241b450(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

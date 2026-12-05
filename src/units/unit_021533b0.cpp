#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002f5cc[];

extern "C" void* fn_021530e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1002f5cc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0215314c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02153240(void* p) { return true; }

extern "C" unsigned data_104a2744;

extern "C" float data_104a2748;

extern "C" float data_104a274c;

extern "C" unsigned data_104a2750;

extern "C" const float data_1002f5c4;

extern "C" const float data_1002f5c8;

extern "C" void fn_021533b0() {
    data_104a2744 = 0;
    data_104a2748 = data_1002f5c4;
    data_104a274c = data_1002f5c8;
    data_104a2750 = 0x8004efu;
}

extern "C" bool fn_021533f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02153434(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02153440(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215344c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02153458(void* p) { return false; }

extern "C" bool fn_02153460(void* p) { return false; }

extern "C" bool fn_02153470(void* p) { return false; }

extern "C" bool fn_02153478(void* p) { return false; }

extern "C" bool fn_02153480(void* p) { return true; }

extern "C" void* fn_0215348c(void*, void*) { return 0; }

extern "C" int fn_02153494(const void*) { return 0; }

extern "C" bool fn_0215349c(void* p) { return true; }

extern "C" void* fn_021534a4(const void*) { return 0; }

extern "C" bool fn_021534ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021534c0(void*) {}

extern "C" void* fn_021534c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02153660(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487de8, data_10487dec, data_1002f5ac, Token,
                            data_10485ed4, data_10486d3c, data_1002f59c, Token, data_10485ed0,
                            data_10486d38, data_1002f58c);

extern "C" bool fn_02153668(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

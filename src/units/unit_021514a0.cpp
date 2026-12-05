#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002ef64[];

extern "C" void* fn_02151180(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1002ef64;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned char*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021511f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02151244(void*, void*) { return true; }

extern "C" void fn_02151334(void*) {}

extern "C" unsigned data_104a25ac;

extern "C" float data_104a25b0;

extern "C" float data_104a25b4;

extern "C" unsigned data_104a25b8;

extern "C" const float data_1002ef5c;

extern "C" const float data_1002ef60;

extern "C" void fn_021514a0() {
    data_104a25ac = 0;
    data_104a25b0 = data_1002ef5c;
    data_104a25b4 = data_1002ef60;
    data_104a25b8 = 0x8004efu;
}

extern "C" bool fn_021514e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02151524(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02151530(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215153c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02151548(void*) { return false; }

extern "C" bool fn_02151550(void*) { return false; }

extern "C" bool fn_02151558(void* p) { return true; }

extern "C" bool fn_02151560(void* p) { return false; }

extern "C" bool fn_02151568(void* p) { return false; }

extern "C" bool fn_02151570(void*) { return true; }

extern "C" void fn_02151578(void*) {}

extern "C" void* fn_0215157c(void*, void*) { return 0; }

extern "C" int fn_02151584(const void*) { return 0; }

extern "C" bool fn_0215158c(void*, void*, void*) { return true; }

extern "C" void* fn_02151594(const void*) { return 0; }

extern "C" bool fn_0215159c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021515b0(void*) {}

extern "C" void* fn_021515b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215174c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487dc0, data_10487dc4, data_1002ef3c, Token,
                            data_10485ed4, data_10486d3c, data_1002ef2c, Token, data_10485ed0,
                            data_10486d38, data_1002ef1c);

extern "C" bool fn_02151754(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

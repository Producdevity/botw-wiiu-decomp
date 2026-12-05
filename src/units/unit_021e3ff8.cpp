#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004b2b0[];

extern "C" void* fn_021e3eec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004b2b0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e3f50(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e3fa4(void*, void*) { return true; }

extern "C" unsigned data_104aab50;

extern "C" float data_104aab54;

extern "C" float data_104aab58;

extern "C" unsigned data_104aab5c;

extern "C" const float data_1004b2a8;

extern "C" const float data_1004b2ac;

extern "C" void fn_021e3ff8() {
    data_104aab50 = 0;
    data_104aab54 = data_1004b2a8;
    data_104aab58 = data_1004b2ac;
    data_104aab5c = 0x8004efu;
}

extern "C" bool fn_021e4038(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e4044(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e4050(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e405c(void*) { return false; }

extern "C" bool fn_021e4064(void*) { return false; }

extern "C" bool fn_021e406c(void* p) { return true; }

extern "C" bool fn_021e4074(void* p) { return false; }

extern "C" bool fn_021e407c(void* p) { return false; }

extern "C" bool fn_021e4084(void*) { return true; }

extern "C" void fn_021e408c(void*) {}

extern "C" void* fn_021e4090(void*, void*) { return 0; }

extern "C" int fn_021e4098(const void*) { return 0; }

extern "C" bool fn_021e40a0(void*, void*, void*) { return true; }

extern "C" void* fn_021e40a8(const void*) { return 0; }

extern "C" bool fn_021e40b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e40c4(void*) {}

extern "C" void* fn_021e40c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e40d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104887f4, data_104887f8, data_1004b298, Token,
                            data_10485ed4, data_10486d3c, data_1004b288, Token, data_10485ed0,
                            data_10486d38, data_1004b278);

extern "C" bool fn_021e40d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

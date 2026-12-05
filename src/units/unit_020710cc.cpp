#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000bf94[];

extern "C" void* fn_02070e00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000bf94;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02070e6c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02070f5c(void*, void*) { return true; }

extern "C" unsigned data_1049b420;

extern "C" float data_1049b424;

extern "C" float data_1049b428;

extern "C" unsigned data_1049b42c;

extern "C" const float data_1000bf8c;

extern "C" const float data_1000bf90;

extern "C" void fn_020710cc() {
    data_1049b420 = 0;
    data_1049b424 = data_1000bf8c;
    data_1049b428 = data_1000bf90;
    data_1049b42c = 0x8004efu;
}

extern "C" bool fn_0207110c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02071150(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207115c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02071168(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02071174(void*) { return false; }

extern "C" bool fn_0207117c(void*) { return false; }

extern "C" void fn_02071188(void*) {}

extern "C" bool fn_0207118c(void*) { return false; }

extern "C" bool fn_02071194(void*) { return false; }

extern "C" bool fn_0207119c(void*) { return true; }

extern "C" void fn_020711a4(void*) {}

extern "C" void* fn_020711a8(void*, void*) { return 0; }

extern "C" int fn_020711b0(const void*) { return 0; }

extern "C" bool fn_020711b8(void*, void*, void*) { return true; }

extern "C" void* fn_020711c0(const void*) { return 0; }

extern "C" bool fn_020711c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020711dc(void*) {}

extern "C" void* fn_020711e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207137c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e60, data_10486e64, data_1000bf68, Token,
                            data_10485ed4, data_10486d3c, data_1000bf58, Token, data_10485ed0,
                            data_10486d38, data_1000bf48);

extern "C" bool fn_02071384(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

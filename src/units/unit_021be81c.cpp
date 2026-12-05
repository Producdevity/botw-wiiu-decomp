#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10042be0[];

extern "C" void* fn_021be558(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10042be0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021be5c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021be618(void*, void*) { return true; }

extern "C" void fn_021be6b0(void*) {}

extern "C" unsigned data_104a96a4;

extern "C" float data_104a96a8;

extern "C" float data_104a96ac;

extern "C" unsigned data_104a96b0;

extern "C" const float data_10042bd8;

extern "C" const float data_10042bdc;

extern "C" void fn_021be81c() {
    data_104a96a4 = 0;
    data_104a96a8 = data_10042bd8;
    data_104a96ac = data_10042bdc;
    data_104a96b0 = 0x8004efu;
}

extern "C" bool fn_021be85c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021be8a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021be8ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021be8b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021be8c4(void*) { return false; }

extern "C" bool fn_021be8cc(void*) { return false; }

extern "C" bool fn_021be8d4(void* p) { return true; }

extern "C" bool fn_021be8dc(void* p) { return false; }

extern "C" bool fn_021be8e4(void* p) { return false; }

extern "C" bool fn_021be8ec(void*) { return true; }

extern "C" void fn_021be8f4(void*) {}

extern "C" void* fn_021be8f8(void*, void*) { return 0; }

extern "C" int fn_021be900(const void*) { return 0; }

extern "C" bool fn_021be908(void*, void*, void*) { return true; }

extern "C" void* fn_021be910(const void*) { return 0; }

extern "C" bool fn_021be918(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021be92c(void*) {}

extern "C" void* fn_021be930(const void*, unsigned int) { return 0; }

extern "C" bool fn_021beac8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488530, data_10488534, data_10042bbc, Token,
                            data_10485ed4, data_10486d3c, data_10042bac, Token, data_10485ed0,
                            data_10486d38, data_10042b9c);

extern "C" bool fn_021bead0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

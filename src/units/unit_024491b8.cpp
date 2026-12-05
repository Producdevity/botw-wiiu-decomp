#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b7850[];

extern "C" const float data_100b7820;

extern "C" void* fn_02448df4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b7850;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(float*)((char*)storage + 24) = data_100b7820;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02448e74(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02448ec8(void* p) { return true; }

extern "C" unsigned data_104c7b60;

extern "C" float data_104c7b64;

extern "C" float data_104c7b68;

extern "C" unsigned data_104c7b6c;

extern "C" const float data_100b7848;

extern "C" const float data_100b784c;

extern "C" void fn_024491b8() {
    data_104c7b60 = 0;
    data_104c7b64 = data_100b7848;
    data_104c7b68 = data_100b784c;
    data_104c7b6c = 0x8004efu;
}

extern "C" bool fn_024491f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0244923c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02449248(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02449254(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02449260(void* p) { return false; }

extern "C" bool fn_02449268(void* p) { return false; }

extern "C" bool fn_02449270(void* p) { return true; }

extern "C" bool fn_02449278(void* p) { return false; }

extern "C" bool fn_02449280(void* p) { return false; }

extern "C" bool fn_02449288(void* p) { return true; }

extern "C" void* fn_02449294(void*, void*) { return 0; }

extern "C" int fn_0244929c(const void*) { return 0; }

extern "C" bool fn_024492a4(void* p) { return true; }

extern "C" void* fn_024492ac(const void*) { return 0; }

extern "C" bool fn_024492b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024492c8(void*) {}

extern "C" void* fn_024492cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02449464(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae14, data_1048ae18, data_100b7810, Token,
                            data_10485ed4, data_10486d3c, data_100b7800, Token, data_10485ed0,
                            data_10486d38, data_100b77f0);

extern "C" bool fn_0244946c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

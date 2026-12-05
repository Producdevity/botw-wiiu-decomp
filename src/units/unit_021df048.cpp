#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10049ea8[];

extern "C" void* fn_021deefc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10049ea8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021def60(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021df03c(void*, void*) { return true; }

extern "C" unsigned data_104aa7f8;

extern "C" float data_104aa7fc;

extern "C" float data_104aa800;

extern "C" unsigned data_104aa804;

extern "C" const float data_10049ea0;

extern "C" const float data_10049ea4;

extern "C" void fn_021df048() {
    data_104aa7f8 = 0;
    data_104aa7fc = data_10049ea0;
    data_104aa800 = data_10049ea4;
    data_104aa804 = 0x8004efu;
}

extern "C" bool fn_021df088(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021df094(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021df0a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021df0ac(void*) { return false; }

extern "C" bool fn_021df0b4(void*) { return false; }

extern "C" void fn_021df0c0(void*) {}

extern "C" bool fn_021df0c4(void* p) { return false; }

extern "C" bool fn_021df0cc(void* p) { return false; }

extern "C" bool fn_021df0d4(void*) { return true; }

extern "C" void fn_021df0dc(void*) {}

extern "C" void* fn_021df0e0(void*, void*) { return 0; }

extern "C" int fn_021df0e8(const void*) { return 0; }

extern "C" bool fn_021df0f0(void*, void*, void*) { return true; }

extern "C" void* fn_021df0f8(const void*) { return 0; }

extern "C" bool fn_021df100(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021df114(void*) {}

extern "C" void* fn_021df118(const void*, unsigned int) { return 0; }

extern "C" bool fn_021df124(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048876c, data_10488770, data_10049e90, Token,
                            data_10485ed4, data_10486d3c, data_10049e80, Token, data_10485ed0,
                            data_10486d38, data_10049e70);

extern "C" bool fn_021df12c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

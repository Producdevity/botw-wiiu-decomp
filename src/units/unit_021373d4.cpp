#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1002a0a4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0213713c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1002a0a4;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021371d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0213725c(void* p) { return true; }

extern "C" unsigned data_104a11a0;

extern "C" float data_104a11a4;

extern "C" float data_104a11a8;

extern "C" unsigned data_104a11ac;

extern "C" const float data_1002a09c;

extern "C" const float data_1002a0a0;

extern "C" void fn_021373d4() {
    data_104a11a0 = 0;
    data_104a11a4 = data_1002a09c;
    data_104a11a8 = data_1002a0a0;
    data_104a11ac = 0x8004efu;
}

extern "C" bool fn_02137414(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02137420(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213742c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02137438(void* p) { return false; }

extern "C" bool fn_02137440(void* p) { return false; }

extern "C" bool fn_02137450(void* p) { return false; }

extern "C" bool fn_02137458(void* p) { return false; }

extern "C" bool fn_02137460(void* p) { return true; }

extern "C" void* fn_0213746c(void*, void*) { return 0; }

extern "C" int fn_02137474(const void*) { return 0; }

extern "C" bool fn_0213747c(void* p) { return true; }

extern "C" void* fn_02137484(const void*) { return 0; }

extern "C" bool fn_0213748c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021374a0(void*) {}

extern "C" void* fn_021374a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02137660(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487bac, data_10487bb0, data_1002a084, Token,
                            data_10485ed4, data_10486d3c, data_1002a074, Token, data_10485ed0,
                            data_10486d38, data_1002a064);

extern "C" bool fn_02137668(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

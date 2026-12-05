#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004a3f0[];

extern "C" void* fn_021e04dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004a3f0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e0540(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e0594(void*, void*) { return true; }

extern "C" void fn_021e0614(void*) {}

extern "C" unsigned data_104aa82c;

extern "C" float data_104aa830;

extern "C" float data_104aa834;

extern "C" unsigned data_104aa838;

extern "C" const float data_1004a3e8;

extern "C" const float data_1004a3ec;

extern "C" void fn_021e061c() {
    data_104aa82c = 0;
    data_104aa830 = data_1004a3e8;
    data_104aa834 = data_1004a3ec;
    data_104aa838 = 0x8004efu;
}

extern "C" bool fn_021e065c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e0668(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e0674(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e0680(void*) { return false; }

extern "C" bool fn_021e0688(void*) { return false; }

extern "C" bool fn_021e0690(void* p) { return true; }

extern "C" bool fn_021e0698(void* p) { return false; }

extern "C" bool fn_021e06a0(void* p) { return false; }

extern "C" bool fn_021e06a8(void*) { return true; }

extern "C" void fn_021e06b0(void*) {}

extern "C" void* fn_021e06b4(void*, void*) { return 0; }

extern "C" int fn_021e06bc(const void*) { return 0; }

extern "C" bool fn_021e06c4(void*, void*, void*) { return true; }

extern "C" void* fn_021e06cc(const void*) { return 0; }

extern "C" bool fn_021e06d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e06e8(void*) {}

extern "C" void* fn_021e06ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e06f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048878c, data_10488790, data_1004a3d8, Token,
                            data_10485ed4, data_10486d3c, data_1004a3c8, Token, data_10485ed0,
                            data_10486d38, data_1004a3b8);

extern "C" bool fn_021e06fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

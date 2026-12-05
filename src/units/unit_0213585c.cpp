#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10029ad8[];

extern "C" void* fn_0213574c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10029ad8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021357b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02135850(void*, void*) { return true; }

extern "C" unsigned data_104a115c;

extern "C" float data_104a1160;

extern "C" float data_104a1164;

extern "C" unsigned data_104a1168;

extern "C" const float data_10029ad0;

extern "C" const float data_10029ad4;

extern "C" void fn_0213585c() {
    data_104a115c = 0;
    data_104a1160 = data_10029ad0;
    data_104a1164 = data_10029ad4;
    data_104a1168 = 0x8004efu;
}

extern "C" bool fn_0213589c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021358a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021358b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021358c0(void*) { return false; }

extern "C" bool fn_021358c8(void*) { return false; }

extern "C" void fn_021358d4(void*) {}

extern "C" bool fn_021358d8(void* p) { return false; }

extern "C" bool fn_021358e0(void* p) { return false; }

extern "C" bool fn_021358e8(void*) { return true; }

extern "C" void fn_021358f0(void*) {}

extern "C" void* fn_021358f4(void*, void*) { return 0; }

extern "C" int fn_021358fc(const void*) { return 0; }

extern "C" bool fn_02135904(void*, void*, void*) { return true; }

extern "C" void* fn_0213590c(const void*) { return 0; }

extern "C" bool fn_02135914(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02135928(void*) {}

extern "C" void* fn_0213592c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02135938(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487b88, data_10487b8c, data_10029ac0, Token,
                            data_10485ed4, data_10486d3c, data_10029ab0, Token, data_10485ed0,
                            data_10486d38, data_10029aa0);

extern "C" bool fn_02135940(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

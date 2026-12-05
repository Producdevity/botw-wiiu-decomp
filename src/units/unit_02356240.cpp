#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008d524[];

extern "C" void* fn_02356034(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008d524;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02356098(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023560ec(void*, void*) { return true; }

extern "C" void fn_02356238(void*) {}

extern "C" unsigned data_104bb2bc;

extern "C" float data_104bb2c0;

extern "C" float data_104bb2c4;

extern "C" unsigned data_104bb2c8;

extern "C" const float data_1008d51c;

extern "C" const float data_1008d520;

extern "C" void fn_02356240() {
    data_104bb2bc = 0;
    data_104bb2c0 = data_1008d51c;
    data_104bb2c4 = data_1008d520;
    data_104bb2c8 = 0x8004efu;
}

extern "C" bool fn_02356280(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235628c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02356298(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023562a4(void*) { return false; }

extern "C" bool fn_023562ac(void*) { return false; }

extern "C" bool fn_023562b4(void* p) { return true; }

extern "C" bool fn_023562bc(void* p) { return false; }

extern "C" bool fn_023562c4(void* p) { return false; }

extern "C" bool fn_023562cc(void*) { return true; }

extern "C" void fn_023562d4(void*) {}

extern "C" void* fn_023562d8(void*, void*) { return 0; }

extern "C" int fn_023562e0(const void*) { return 0; }

extern "C" bool fn_023562e8(void*, void*, void*) { return true; }

extern "C" void* fn_023562f0(const void*) { return 0; }

extern "C" bool fn_023562f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235630c(void*) {}

extern "C" void* fn_02356310(const void*, unsigned int) { return 0; }

extern "C" bool fn_02356318(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a064, data_1048a068, data_1008d4e0, Token,
                            data_10485ed4, data_10486d3c, data_1008d4d0, Token, data_10485ed0,
                            data_10486d38, data_1008d4c0);

extern "C" bool fn_02356320(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

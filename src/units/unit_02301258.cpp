#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007e4b0[];

extern "C" void* fn_02301170(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007e4b0;
    return storage;
}

extern "C" unsigned data_104b6258;

extern "C" float data_104b625c;

extern "C" float data_104b6260;

extern "C" unsigned data_104b6264;

extern "C" const float data_1007e4a8;

extern "C" const float data_1007e4ac;

extern "C" void fn_02301258() {
    data_104b6258 = 0;
    data_104b625c = data_1007e4a8;
    data_104b6260 = data_1007e4ac;
    data_104b6264 = 0x8004efu;
}

extern "C" bool fn_02301298(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023012a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023012b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023012bc(void*) { return false; }

extern "C" bool fn_023012c4(void*) { return false; }

extern "C" bool fn_023012cc(void*, void*) { return true; }

extern "C" void fn_023012d8(void*) {}

extern "C" bool fn_023012e0(void* p) { return false; }

extern "C" bool fn_023012e8(void* p) { return false; }

extern "C" bool fn_023012f0(void*) { return true; }

extern "C" void fn_023012f8(void*) {}

extern "C" void* fn_023012fc(void*, void*) { return 0; }

extern "C" int fn_02301304(const void*) { return 0; }

extern "C" bool fn_0230130c(void*, void*, void*) { return true; }

extern "C" void* fn_02301314(const void*) { return 0; }

extern "C" bool fn_0230131c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02301330(void*) {}

extern "C" void* fn_02301334(const void*, unsigned int) { return 0; }

extern "C" bool fn_02301340(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b58, data_10489b5c, data_1007e498, Token,
                            data_10485ed4, data_10486d3c, data_1007e488, Token, data_10485ed0,
                            data_10486d38, data_1007e478);

extern "C" bool fn_02301348(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

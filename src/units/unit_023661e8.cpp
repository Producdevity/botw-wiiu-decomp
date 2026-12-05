#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10090200[];

extern "C" void* fn_02365fd4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10090200;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02366038(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0236608c(void*, void*) { return true; }

extern "C" void fn_023661e0(void*) {}

extern "C" unsigned data_104bbf38;

extern "C" float data_104bbf3c;

extern "C" float data_104bbf40;

extern "C" unsigned data_104bbf44;

extern "C" const float data_100901f8;

extern "C" const float data_100901fc;

extern "C" void fn_023661e8() {
    data_104bbf38 = 0;
    data_104bbf3c = data_100901f8;
    data_104bbf40 = data_100901fc;
    data_104bbf44 = 0x8004efu;
}

extern "C" bool fn_02366228(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02366234(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02366240(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236624c(void*) { return false; }

extern "C" bool fn_02366254(void*) { return false; }

extern "C" bool fn_0236625c(void* p) { return true; }

extern "C" bool fn_02366264(void* p) { return false; }

extern "C" bool fn_0236626c(void* p) { return false; }

extern "C" bool fn_02366274(void*) { return true; }

extern "C" void fn_0236627c(void*) {}

extern "C" void* fn_02366280(void*, void*) { return 0; }

extern "C" int fn_02366288(const void*) { return 0; }

extern "C" bool fn_02366290(void*, void*, void*) { return true; }

extern "C" void* fn_02366298(const void*) { return 0; }

extern "C" bool fn_023662a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023662b4(void*) {}

extern "C" void* fn_023662b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023662c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a154, data_1048a158, data_100901e0, Token,
                            data_10485ed4, data_10486d3c, data_100901d0, Token, data_10485ed0,
                            data_10486d38, data_100901c0);

extern "C" bool fn_023662c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

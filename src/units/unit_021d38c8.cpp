#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10046a24[];

extern "C" void* fn_021d37d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10046a24;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021d383c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021d3890(void*, void*) { return true; }

extern "C" void fn_021d38c0(void*) {}

extern "C" unsigned data_104aa088;

extern "C" float data_104aa08c;

extern "C" float data_104aa090;

extern "C" unsigned data_104aa094;

extern "C" const float data_10046a1c;

extern "C" const float data_10046a20;

extern "C" void fn_021d38c8() {
    data_104aa088 = 0;
    data_104aa08c = data_10046a1c;
    data_104aa090 = data_10046a20;
    data_104aa094 = 0x8004efu;
}

extern "C" bool fn_021d3908(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d3914(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d3920(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d392c(void*) { return false; }

extern "C" bool fn_021d3934(void*) { return false; }

extern "C" bool fn_021d393c(void* p) { return true; }

extern "C" bool fn_021d3944(void* p) { return false; }

extern "C" bool fn_021d394c(void* p) { return false; }

extern "C" bool fn_021d3954(void*) { return true; }

extern "C" void fn_021d395c(void*) {}

extern "C" void* fn_021d3960(void*, void*) { return 0; }

extern "C" int fn_021d3968(const void*) { return 0; }

extern "C" bool fn_021d3970(void*, void*, void*) { return true; }

extern "C" void* fn_021d3978(const void*) { return 0; }

extern "C" bool fn_021d3980(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d3994(void*) {}

extern "C" void* fn_021d3998(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d39a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048863c, data_10488640, data_10046a0c, Token,
                            data_10485ed4, data_10486d3c, data_100469fc, Token, data_10485ed0,
                            data_10486d38, data_100469ec);

extern "C" bool fn_021d39a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

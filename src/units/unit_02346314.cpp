#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008b1ec[];

extern "C" void* fn_02346224(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008b1ec;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02346288(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02346308(void*, void*) { return true; }

extern "C" unsigned data_104b9d4c;

extern "C" float data_104b9d50;

extern "C" float data_104b9d54;

extern "C" unsigned data_104b9d58;

extern "C" const float data_1008b1e4;

extern "C" const float data_1008b1e8;

extern "C" void fn_02346314() {
    data_104b9d4c = 0;
    data_104b9d50 = data_1008b1e4;
    data_104b9d54 = data_1008b1e8;
    data_104b9d58 = 0x8004efu;
}

extern "C" bool fn_02346354(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02346360(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234636c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02346378(void*) { return false; }

extern "C" bool fn_02346380(void*) { return false; }

extern "C" void fn_0234638c(void*) {}

extern "C" bool fn_02346390(void* p) { return false; }

extern "C" bool fn_02346398(void* p) { return false; }

extern "C" bool fn_023463a0(void*) { return true; }

extern "C" void fn_023463a8(void*) {}

extern "C" void* fn_023463ac(void*, void*) { return 0; }

extern "C" int fn_023463b4(const void*) { return 0; }

extern "C" bool fn_023463bc(void*, void*, void*) { return true; }

extern "C" void* fn_023463c4(const void*) { return 0; }

extern "C" bool fn_023463cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023463e0(void*) {}

extern "C" void* fn_023463e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023463f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fac, data_10489fb0, data_1008b1d4, Token,
                            data_10485ed4, data_10486d3c, data_1008b1c4, Token, data_10485ed0,
                            data_10486d38, data_1008b1b4);

extern "C" bool fn_023463f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009c3d4[];

extern "C" void* fn_023a92bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009c3d4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a9320(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a9374(void*, void*) { return true; }

extern "C" unsigned data_104bfbd4;

extern "C" float data_104bfbd8;

extern "C" float data_104bfbdc;

extern "C" unsigned data_104bfbe0;

extern "C" const float data_1009c3cc;

extern "C" const float data_1009c3d0;

extern "C" void fn_023a9414() {
    data_104bfbd4 = 0;
    data_104bfbd8 = data_1009c3cc;
    data_104bfbdc = data_1009c3d0;
    data_104bfbe0 = 0x8004efu;
}

extern "C" bool fn_023a9454(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a9460(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a946c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a9478(void*) { return false; }

extern "C" bool fn_023a9480(void*) { return false; }

extern "C" bool fn_023a9488(void* p) { return true; }

extern "C" bool fn_023a9490(void* p) { return false; }

extern "C" bool fn_023a9498(void* p) { return false; }

extern "C" bool fn_023a94a0(void*) { return true; }

extern "C" void fn_023a94a8(void*) {}

extern "C" void* fn_023a94ac(void*, void*) { return 0; }

extern "C" int fn_023a94b4(const void*) { return 0; }

extern "C" bool fn_023a94bc(void*, void*, void*) { return true; }

extern "C" void* fn_023a94c4(const void*) { return 0; }

extern "C" bool fn_023a94cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a94e0(void*) {}

extern "C" void* fn_023a94e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a94ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a554, data_1048a558, data_1009c3b4, Token,
                            data_10485ed4, data_10486d3c, data_1009c3a4, Token, data_10485ed0,
                            data_10486d38, data_1009c394);

extern "C" bool fn_023a94f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

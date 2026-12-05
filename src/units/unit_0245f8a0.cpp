#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104c8c08;

extern "C" float data_104c8c0c;

extern "C" float data_104c8c10;

extern "C" unsigned data_104c8c14;

extern "C" const float data_100bba44;

extern "C" const float data_100bba48;

extern "C" void fn_0245f8a0() {
    data_104c8c08 = 0;
    data_104c8c0c = data_100bba44;
    data_104c8c10 = data_100bba48;
    data_104c8c14 = 0x8004efu;
}

extern "C" bool fn_0245f8e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245f8ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245f8f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245f904(void* p) { return false; }

extern "C" bool fn_0245f90c(void* p) { return false; }

extern "C" bool fn_0245f914(void* p) { return true; }

extern "C" bool fn_0245f91c(void* p) { return false; }

extern "C" bool fn_0245f924(void* p) { return false; }

extern "C" bool fn_0245f92c(void* p) { return true; }

extern "C" void* fn_0245f938(void*, void*) { return 0; }

extern "C" int fn_0245f940(const void*) { return 0; }

extern "C" bool fn_0245f948(void* p) { return true; }

extern "C" void* fn_0245f950(const void*) { return 0; }

extern "C" bool fn_0245f958(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245f96c(void*) {}

extern "C" void* fn_0245f970(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245f978(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048af90, data_1048af94, data_100bb9d8, Pointer,
                            data_10488744, data_10488748, data_100bb9c8, Pointer, data_104875b8,
                            data_104875bc, data_100bb9b8, Token, data_10485ed4, data_10486d3c,
                            data_100bb9a8, Token, data_10485ed0, data_10486d38, data_100bb998);

extern "C" bool fn_0245f980(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

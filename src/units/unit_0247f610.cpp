#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03306e90(void*, unsigned int);

extern "C" unsigned char data_100c11ac[];

extern "C" void fn_0247f838(void* self, int flags) {
    unsigned char* vtable = data_100c11ac;
    if (self != 0) {
        *(unsigned char**)((char*)self + 292) = vtable;
        fn_03306e90(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_0247f898(void* p) { return true; }

extern "C" const float data_100c1030;

extern "C" float fn_0247f8a0(void* p) { return data_100c1030; }

extern "C" float fn_0247f8bc(void* p) { return data_100c1030; }

extern "C" bool fn_0247f8c8(void* p) { return false; }

extern "C" const float data_100c1034;

extern "C" float fn_0247f8d0(void* p) { return data_100c1034; }

extern "C" bool fn_0247f8e0(void* p) { return false; }

extern "C" bool fn_0247f8ec(void* p) { return false; }

extern "C" float fn_0247f908(void* p) { return data_100c1034; }

extern "C" float fn_0247f914(void* p) { return data_100c1030; }

extern "C" float fn_0247f920(void* p) { return data_100c1030; }

extern "C" float fn_0247f92c(void* p) { return data_100c1030; }

extern "C" float fn_0247f938(void* p) { return data_100c1030; }

extern "C" float fn_0247f944(void* p) { return data_100c1030; }

extern "C" float fn_0247f950(void* p) { return data_100c1030; }

extern "C" float fn_0247f95c(void* p) { return data_100c1030; }

extern "C" bool fn_0247f968(void* p) { return false; }

extern "C" bool fn_0247f970(void* p) { return false; }

extern "C" void fn_0247f978(void* p, float v) { *(float*)((char*)p + 444) = v; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104868d4, data_1048b0b8, data_100c0fd4, Token,
                            data_104868d0, data_104868cc, data_100c0fc4, Token, data_104862fc,
                            data_104868c8, data_100c0fb4);

extern "C" bool fn_0247f980(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

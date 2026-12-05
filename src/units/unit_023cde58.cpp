#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void fn_02b7d5b8(void*);

extern "C" unsigned char data_100a291c[];

extern "C" const float data_100a2890;

extern "C" void* fn_023cd2f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a291c;
    {
        char* m1 = (char*)storage + 16;
        if (!m1)
            m1 = (char*)fn_0308e578(20);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
        }
    }
    *(unsigned char*)((char*)storage + 36) = 0;
    {
        char* m2 = (char*)storage + 40;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_100a2890;
            *(float*)(m2 + 4) = data_100a2890;
            *(float*)(m2 + 8) = data_100a2890;
        }
    }
    fn_02b7d5b8((char*)storage + 52);
    return storage;
}

typedef int s32;

extern "C" void fn_02b7d648(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_023cd3c0(void* object, s32 flags) {
    if (object != 0) {
        fn_02b7d648((char*)object + 0x34, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_023ce0a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ce0ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ce0b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ce0c4(void* p) { return false; }

extern "C" bool fn_023ce0cc(void* p) { return false; }

extern "C" bool fn_023ce0d4(void* p) { return true; }

extern "C" bool fn_023ce0dc(void* p) { return false; }

extern "C" bool fn_023ce0e4(void* p) { return false; }

extern "C" bool fn_023ce0ec(void* p) { return true; }

extern "C" void* fn_023ce0f8(void*, void*) { return 0; }

extern "C" int fn_023ce100(const void*) { return 0; }

extern "C" bool fn_023ce108(void* p) { return true; }

extern "C" void* fn_023ce110(const void*) { return 0; }

extern "C" bool fn_023ce118(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ce12c(void*) {}

extern "C" void* fn_023ce130(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ce138(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a740, data_1048a73c, data_100a2850, Token,
                            data_10485ed4, data_10486d3c, data_100a2830, Token, data_10485ed0,
                            data_10486d38, data_100a2820);

extern "C" bool fn_023ce140(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

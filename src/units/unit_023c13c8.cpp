#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a0d98[];

extern "C" const float data_100a0c7c;

extern "C" void* fn_023c01e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a0d98;
    {
        char* m1 = (char*)storage + 16;
        if (!m1)
            m1 = (char*)fn_0308e578(16);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
        }
    }
    *(unsigned char*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 33) = 0;
    *(unsigned char*)((char*)storage + 34) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    {
        char* m2 = (char*)storage + 40;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_100a0c7c;
            *(float*)(m2 + 4) = data_100a0c7c;
            *(float*)(m2 + 8) = data_100a0c7c;
        }
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023c02b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023c0304(void* p) { return true; }

extern "C" bool fn_023c15f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023c1634(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023c1640(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023c164c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023c1658(void* p) { return false; }

extern "C" bool fn_023c1660(void* p) { return false; }

extern "C" bool fn_023c1668(void* p) { return true; }

extern "C" bool fn_023c1670(void* p) { return false; }

extern "C" bool fn_023c1678(void* p) { return false; }

extern "C" bool fn_023c1680(void* p) { return true; }

extern "C" void* fn_023c168c(void*, void*) { return 0; }

extern "C" int fn_023c1694(const void*) { return 0; }

extern "C" bool fn_023c169c(void* p) { return true; }

extern "C" void* fn_023c16a4(const void*) { return 0; }

extern "C" bool fn_023c16ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c16c0(void*) {}

extern "C" void* fn_023c16c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c185c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6dc, data_1048a6e0, data_100a0c0c, Token,
                            data_10485ed4, data_10486d3c, data_100a0bfc, Token, data_10485ed0,
                            data_10486d38, data_100a0bec);

extern "C" bool fn_023c1864(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

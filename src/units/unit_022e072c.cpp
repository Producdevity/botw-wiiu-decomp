#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10078be4[];

extern "C" const float data_10078b70;

extern "C" void* fn_022e0114(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10078be4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    {
        char* m1 = (char*)storage + 24;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 36;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_10078b70;
            *(float*)(m2 + 4) = data_10078b70;
            *(float*)(m2 + 8) = data_10078b70;
        }
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e01d4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022e0228(void* p) { return true; }

extern "C" bool fn_022e078c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e0798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e07a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e07b0(void* p) { return false; }

extern "C" bool fn_022e07b8(void* p) { return false; }

extern "C" bool fn_022e07c0(void* p) { return true; }

extern "C" bool fn_022e07c8(void* p) { return false; }

extern "C" bool fn_022e07d0(void* p) { return false; }

extern "C" bool fn_022e07d8(void* p) { return true; }

extern "C" void* fn_022e07e4(void*, void*) { return 0; }

extern "C" int fn_022e07ec(const void*) { return 0; }

extern "C" bool fn_022e07f4(void* p) { return true; }

extern "C" void* fn_022e07fc(const void*) { return 0; }

extern "C" bool fn_022e0804(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e0818(void*) {}

extern "C" void* fn_022e081c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e0824(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048993c, data_10489940, data_10078b50, Token,
                            data_10485ed4, data_10486d3c, data_10078b40, Token, data_10485ed0,
                            data_10486d38, data_10078b30);

extern "C" bool fn_022e082c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

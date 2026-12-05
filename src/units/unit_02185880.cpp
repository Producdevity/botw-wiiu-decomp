#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02185140(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10038fbc[];

extern "C" void* fn_02185148(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(168);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10038fbc;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    {
        char* m1 = (char*)storage + 28;
        if (!m1)
            m1 = (char*)fn_0308e578(4);
        if (m1) {
            *(unsigned*)(m1) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 32;
        if (!m2)
            m2 = (char*)fn_0308e578(4);
        if (m2) {
            *(unsigned*)(m2) = 0;
        }
    }
    {
        char* m3 = (char*)storage + 36;
        if (!m3)
            m3 = (char*)fn_0308e578(4);
        if (m3) {
            *(unsigned*)(m3) = 0;
        }
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02185210(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_02185264() { return 1; }

extern "C" unsigned data_104a5f1c;

extern "C" float data_104a5f20;

extern "C" float data_104a5f24;

extern "C" unsigned data_104a5f28;

extern "C" const float data_10038fb4;

extern "C" const float data_10038fb8;

extern "C" void fn_02185880() {
    data_104a5f1c = 0;
    data_104a5f20 = data_10038fb4;
    data_104a5f24 = data_10038fb8;
    data_104a5f28 = 0x8004efu;
}

extern "C" bool fn_021858c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02185904(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02185910(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218591c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02185928(void* p) { return false; }

extern "C" bool fn_02185930(void* p) { return false; }

extern "C" bool fn_02185938(void* p) { return true; }

extern "C" bool fn_02185940(void* p) { return true; }

extern "C" void* fn_0218594c(void*, void*) { return 0; }

extern "C" int fn_02185954(const void*) { return 0; }

extern "C" bool fn_0218595c(void* p) { return true; }

extern "C" void* fn_02185964(const void*) { return 0; }

extern "C" bool fn_0218596c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02185980(void*) {}

extern "C" void* fn_02185984(const void*, unsigned int) { return 0; }

extern "C" bool fn_02185b1c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488180, data_10488184, data_10038f6c, Token,
                            data_10485ed4, data_10486d3c, data_10038f4c, Token, data_10485ed0,
                            data_10486d38, data_10038f3c);

extern "C" bool fn_02185b24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0325f318(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0325f324(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0325f330(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0325f33c(void*) { return false; }

extern "C" bool fn_0325f344(void*) { return false; }

extern "C" bool fn_0325f34c(void* p) { return true; }

extern "C" bool fn_0325f354(void* p) { return false; }

extern "C" bool fn_0325f35c(void*) { return true; }

extern "C" void fn_0325f364(void*) {}

extern "C" void* fn_0325f368(void*, void*) { return 0; }

extern "C" int fn_0325f370(const void*) { return 0; }

extern "C" bool fn_0325f378(void*, void*, void*) { return true; }

extern "C" void* fn_0325f380(const void*) { return 0; }

extern "C" bool fn_0325f388(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0325f39c(void*) {}

extern "C" void* fn_0325f3a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0325f3a8(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10299704[];

extern "C" void* fn_0325f3b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10299704;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" unsigned data_1054c8b0;

extern "C" float data_1054c8b4;

extern "C" float data_1054c8b8;

extern "C" unsigned data_1054c8bc;

extern "C" const float data_102996fc;

extern "C" const float data_10299700;

extern "C" void fn_0325fe0c() {
    data_1054c8b0 = 0;
    data_1054c8b4 = data_102996fc;
    data_1054c8b8 = data_10299700;
    data_1054c8bc = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fbc0, data_104928f8, data_10299690, Token,
                            data_10485ed4, data_10486d3c, data_10299670, Token, data_10485ed0,
                            data_10486d38, data_10299660);

extern "C" bool fn_0325fe4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

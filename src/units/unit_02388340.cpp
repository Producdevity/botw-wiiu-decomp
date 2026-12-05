#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10095a60[];

extern "C" void* fn_02388248(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10095a60;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023882ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02388334(void*, void*) { return true; }

extern "C" bool fn_02388568(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02388574(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02388580(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238858c(void*) { return false; }

extern "C" bool fn_02388594(void*) { return false; }

extern "C" void fn_023885a0(void*) {}

extern "C" bool fn_023885a4(void* p) { return false; }

extern "C" bool fn_023885ac(void* p) { return false; }

extern "C" bool fn_023885b4(void*) { return true; }

extern "C" void fn_023885bc(void*) {}

extern "C" void* fn_023885c0(void*, void*) { return 0; }

extern "C" int fn_023885c8(const void*) { return 0; }

extern "C" bool fn_023885d0(void*, void*, void*) { return true; }

extern "C" void* fn_023885d8(const void*) { return 0; }

extern "C" bool fn_023885e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023885f4(void*) {}

extern "C" void* fn_023885f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02388604(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a320, data_1048a324, data_10095a3c, Token,
                            data_10485ed4, data_10486d3c, data_10095a2c, Token, data_10485ed0,
                            data_10486d38, data_10095a1c);

extern "C" bool fn_0238860c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

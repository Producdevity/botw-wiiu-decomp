#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102d0f98[];

extern "C" void* fn_034fd69c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102d0f98;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_034fd700(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_034fd784(void*, void*) { return true; }

extern "C" bool fn_034fd810(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_034fd81c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_034fd828(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_034fd834(void*) { return false; }

extern "C" bool fn_034fd83c(void*) { return false; }

extern "C" void fn_034fd848(void*) {}

extern "C" bool fn_034fd84c(void* p) { return false; }

extern "C" bool fn_034fd854(void* p) { return false; }

extern "C" bool fn_034fd85c(void*) { return true; }

extern "C" void fn_034fd864(void*) {}

extern "C" void* fn_034fd868(void*, void*) { return 0; }

extern "C" int fn_034fd870(const void*) { return 0; }

extern "C" bool fn_034fd878(void*, void*, void*) { return true; }

extern "C" void* fn_034fd880(const void*) { return 0; }

extern "C" bool fn_034fd888(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_034fd89c(void*) {}

extern "C" void* fn_034fd8a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_034fd8ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fce4, data_10493fd8, data_102d0f80, Token,
                            data_10485ed4, data_10486d3c, data_102d0f70, Token, data_10485ed0,
                            data_10486d38, data_102d0f60);

extern "C" bool fn_034fd8b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

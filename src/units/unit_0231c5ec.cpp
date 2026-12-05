#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10084c38[];

extern "C" void* fn_0231c460(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10084c38;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231c4c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231c800(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231c80c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231c818(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231c824(void*) { return false; }

extern "C" bool fn_0231c82c(void*) { return false; }

extern "C" bool fn_0231c834(void*, void*) { return true; }

extern "C" void fn_0231c840(void*) {}

extern "C" bool fn_0231c848(void* p) { return false; }

extern "C" bool fn_0231c850(void* p) { return false; }

extern "C" bool fn_0231c858(void*) { return true; }

extern "C" void fn_0231c860(void*) {}

extern "C" void* fn_0231c864(void*, void*) { return 0; }

extern "C" int fn_0231c86c(const void*) { return 0; }

extern "C" bool fn_0231c874(void*, void*, void*) { return true; }

extern "C" void* fn_0231c87c(const void*) { return 0; }

extern "C" bool fn_0231c884(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231c898(void*) {}

extern "C" void* fn_0231c89c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231c8a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d98, data_10489d9c, data_10084bf4, Token,
                            data_10485ed4, data_10486d3c, data_10084be4, Token, data_10485ed0,
                            data_10486d38, data_10084bd4);

extern "C" bool fn_0231c8b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

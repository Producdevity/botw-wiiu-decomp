#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10085010[];

extern "C" void* fn_0231d104(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10085010;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231d168(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231d4e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231d4ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231d4f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231d504(void*) { return false; }

extern "C" bool fn_0231d50c(void*) { return false; }

extern "C" bool fn_0231d514(void*, void*) { return true; }

extern "C" void fn_0231d520(void*) {}

extern "C" bool fn_0231d528(void* p) { return false; }

extern "C" bool fn_0231d530(void* p) { return false; }

extern "C" bool fn_0231d538(void*) { return true; }

extern "C" void fn_0231d540(void*) {}

extern "C" void* fn_0231d544(void*, void*) { return 0; }

extern "C" int fn_0231d54c(const void*) { return 0; }

extern "C" bool fn_0231d554(void*, void*, void*) { return true; }

extern "C" void* fn_0231d55c(const void*) { return 0; }

extern "C" bool fn_0231d564(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231d578(void*) {}

extern "C" void* fn_0231d57c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231d588(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489db0, data_10489db4, data_10084fdc, Token,
                            data_10485ed4, data_10486d3c, data_10084fcc, Token, data_10485ed0,
                            data_10486d38, data_10084fbc);

extern "C" bool fn_0231d590(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

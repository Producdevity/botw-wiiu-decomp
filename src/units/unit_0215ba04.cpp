#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003104c[];

extern "C" void* fn_0215b888(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003104c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0215b8ec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0215b9f8(void*, void*) { return true; }

extern "C" bool fn_0215c11c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215c128(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215c134(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215c140(void*) { return false; }

extern "C" bool fn_0215c148(void*) { return false; }

extern "C" void fn_0215c154(void*) {}

extern "C" bool fn_0215c158(void* p) { return false; }

extern "C" bool fn_0215c160(void* p) { return false; }

extern "C" bool fn_0215c168(void*) { return true; }

extern "C" void fn_0215c170(void*) {}

extern "C" void* fn_0215c174(void*, void*) { return 0; }

extern "C" int fn_0215c17c(const void*) { return 0; }

extern "C" bool fn_0215c184(void*, void*, void*) { return true; }

extern "C" void* fn_0215c18c(const void*) { return 0; }

extern "C" bool fn_0215c194(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215c1a8(void*) {}

extern "C" void* fn_0215c1ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215c1b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e8c, data_10487e90, data_10030e48, Token,
                            data_10485ed4, data_10486d3c, data_10030e38, Token, data_10485ed0,
                            data_10486d38, data_10030e28);

extern "C" bool fn_0215c1c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

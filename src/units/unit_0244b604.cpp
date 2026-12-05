#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b83f0[];

extern "C" void* fn_0244b4bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b83f0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244b520(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244b574(void*, void*) { return true; }

extern "C" void fn_0244b5fc(void*) {}

extern "C" bool fn_0244b818(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244b824(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244b830(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244b83c(void*) { return false; }

extern "C" bool fn_0244b844(void*) { return false; }

extern "C" bool fn_0244b84c(void* p) { return true; }

extern "C" bool fn_0244b854(void* p) { return false; }

extern "C" bool fn_0244b85c(void* p) { return false; }

extern "C" bool fn_0244b864(void*) { return true; }

extern "C" void fn_0244b86c(void*) {}

extern "C" void* fn_0244b870(void*, void*) { return 0; }

extern "C" int fn_0244b878(const void*) { return 0; }

extern "C" bool fn_0244b880(void*, void*, void*) { return true; }

extern "C" void* fn_0244b888(const void*) { return 0; }

extern "C" bool fn_0244b890(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244b8a4(void*) {}

extern "C" void* fn_0244b8a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244b8b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae64, data_1048ae68, data_100b83cc, Token,
                            data_10485ed4, data_10486d3c, data_100b83bc, Token, data_10485ed0,
                            data_10486d38, data_100b83ac);

extern "C" bool fn_0244b8b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

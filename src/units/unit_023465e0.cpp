#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008b330[];

extern "C" void* fn_023464b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008b330;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02346518(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023465d4(void*, void*) { return true; }

extern "C" bool fn_02346808(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02346814(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02346820(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234682c(void*) { return false; }

extern "C" bool fn_02346834(void*) { return false; }

extern "C" void fn_02346840(void*) {}

extern "C" bool fn_02346844(void* p) { return false; }

extern "C" bool fn_0234684c(void* p) { return false; }

extern "C" bool fn_02346854(void*) { return true; }

extern "C" void fn_0234685c(void*) {}

extern "C" void* fn_02346860(void*, void*) { return 0; }

extern "C" int fn_02346868(const void*) { return 0; }

extern "C" bool fn_02346870(void*, void*, void*) { return true; }

extern "C" void* fn_02346878(const void*) { return 0; }

extern "C" bool fn_02346880(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02346894(void*) {}

extern "C" void* fn_02346898(const void*, unsigned int) { return 0; }

extern "C" bool fn_023468a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fb4, data_10489fb8, data_1008b30c, Token,
                            data_10485ed4, data_10486d3c, data_1008b2fc, Token, data_10485ed0,
                            data_10486d38, data_1008b2ec);

extern "C" bool fn_023468ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003d800[];

extern "C" void* fn_021a253c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003d800;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a25a0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_03077754(void* context);

extern "C" int fn_021a25f4(void* context) {
    fn_03077754(context);
    return true;
}

extern "C" bool fn_021a2618(void*, void*) { return true; }

extern "C" bool fn_021a2838(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a2844(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a2850(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a285c(void*) { return false; }

extern "C" bool fn_021a2864(void*) { return false; }

extern "C" void fn_021a2870(void*) {}

extern "C" bool fn_021a2874(void* p) { return false; }

extern "C" bool fn_021a287c(void* p) { return false; }

extern "C" bool fn_021a2884(void*) { return true; }

extern "C" void fn_021a288c(void*) {}

extern "C" void* fn_021a2890(void*, void*) { return 0; }

extern "C" int fn_021a2898(const void*) { return 0; }

extern "C" bool fn_021a28a0(void*, void*, void*) { return true; }

extern "C" void* fn_021a28a8(const void*) { return 0; }

extern "C" bool fn_021a28b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a28c4(void*) {}

extern "C" void* fn_021a28c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a28d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488350, data_10488354, data_1003d7dc, Token,
                            data_10485ed4, data_10486d3c, data_1003d7cc, Token, data_10485ed0,
                            data_10486d38, data_1003d7bc);

extern "C" bool fn_021a28dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

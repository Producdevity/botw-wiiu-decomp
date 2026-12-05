#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003310c[];

extern "C" void* fn_021649f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003310c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02164a64(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02164ab8(void*, void*) { return true; }

extern "C" void fn_02164b38(void*) {}

extern "C" bool fn_02164d54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02164d60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02164d6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02164d78(void*) { return false; }

extern "C" bool fn_02164d80(void*) { return false; }

extern "C" bool fn_02164d88(void* p) { return true; }

extern "C" bool fn_02164d90(void* p) { return false; }

extern "C" bool fn_02164d98(void* p) { return false; }

extern "C" bool fn_02164da0(void*) { return true; }

extern "C" void fn_02164da8(void*) {}

extern "C" void* fn_02164dac(void*, void*) { return 0; }

extern "C" int fn_02164db4(const void*) { return 0; }

extern "C" bool fn_02164dbc(void*, void*, void*) { return true; }

extern "C" void* fn_02164dc4(const void*) { return 0; }

extern "C" bool fn_02164dcc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02164de0(void*) {}

extern "C" void* fn_02164de4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02164dec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f54, data_10487f58, data_100330e8, Token,
                            data_10485ed4, data_10486d3c, data_100330d8, Token, data_10485ed0,
                            data_10486d38, data_100330c8);

extern "C" bool fn_02164df4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10075fe8[];

extern "C" void* fn_022c86ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10075fe8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c8710(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022c8764(void*, void*) { return true; }

extern "C" void fn_022c8814(void*) {}

extern "C" bool fn_022c8a48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c8a54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c8a60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c8a6c(void*) { return false; }

extern "C" bool fn_022c8a74(void*) { return false; }

extern "C" bool fn_022c8a7c(void* p) { return true; }

extern "C" bool fn_022c8a84(void* p) { return false; }

extern "C" bool fn_022c8a8c(void* p) { return false; }

extern "C" bool fn_022c8a94(void*) { return true; }

extern "C" void fn_022c8a9c(void*) {}

extern "C" void* fn_022c8aa0(void*, void*) { return 0; }

extern "C" int fn_022c8aa8(const void*) { return 0; }

extern "C" bool fn_022c8ab0(void*, void*, void*) { return true; }

extern "C" void* fn_022c8ab8(const void*) { return 0; }

extern "C" bool fn_022c8ac0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c8ad4(void*) {}

extern "C" void* fn_022c8ad8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c8ae0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489868, data_1048986c, data_10075fc4, Token,
                            data_10485ed4, data_10486d3c, data_10075fb4, Token, data_10485ed0,
                            data_10486d38, data_10075fa4);

extern "C" bool fn_022c8ae8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10082c90[];

extern "C" void* fn_02311f80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10082c90;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02311fe4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void* fn_03076b58(void* self);

extern "C" void fn_03076a7c(void* value);

extern "C" bool fn_02312038(void* self) {
    void* value = fn_03076b58(self);
    if (value) {
        fn_03076a7c(value);
        return true;
    }
    return false;
}

extern "C" bool fn_02312290(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231229c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023122a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023122b4(void*) { return false; }

extern "C" bool fn_023122bc(void*) { return false; }

extern "C" bool fn_023122c4(void*, void*) { return true; }

extern "C" void fn_023122d0(void*) {}

extern "C" bool fn_023122d8(void* p) { return false; }

extern "C" bool fn_023122e0(void* p) { return false; }

extern "C" bool fn_023122e8(void*) { return true; }

extern "C" void fn_023122f0(void*) {}

extern "C" void* fn_023122f4(void*, void*) { return 0; }

extern "C" int fn_023122fc(const void*) { return 0; }

extern "C" bool fn_02312304(void*, void*, void*) { return true; }

extern "C" void* fn_0231230c(const void*) { return 0; }

extern "C" bool fn_02312314(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02312328(void*) {}

extern "C" void* fn_0231232c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02312338(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ce8, data_10489cec, data_10082c6c, Token,
                            data_10485ed4, data_10486d3c, data_10082c5c, Token, data_10485ed0,
                            data_10486d38, data_10082c4c);

extern "C" bool fn_02312340(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

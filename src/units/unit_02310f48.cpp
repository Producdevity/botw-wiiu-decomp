#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008288c[];

extern "C" void* fn_02310e54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008288c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02310eb8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02310f3c(void*, void*) { return true; }

extern "C" bool fn_0231115c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02311168(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02311174(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02311180(void*) { return false; }

extern "C" bool fn_02311188(void*) { return false; }

extern "C" void fn_02311194(void*) {}

extern "C" bool fn_02311198(void* p) { return false; }

extern "C" bool fn_023111a0(void* p) { return false; }

extern "C" bool fn_023111a8(void*) { return true; }

extern "C" void fn_023111b0(void*) {}

extern "C" void* fn_023111b4(void*, void*) { return 0; }

extern "C" int fn_023111bc(const void*) { return 0; }

extern "C" bool fn_023111c4(void*, void*, void*) { return true; }

extern "C" void* fn_023111cc(const void*) { return 0; }

extern "C" bool fn_023111d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023111e8(void*) {}

extern "C" void* fn_023111ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_023111f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489cd0, data_10489cd4, data_10082868, Token,
                            data_10485ed4, data_10486d3c, data_10082858, Token, data_10485ed0,
                            data_10486d38, data_10082848);

extern "C" bool fn_02311200(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

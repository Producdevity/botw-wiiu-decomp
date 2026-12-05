#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100ac7ec[];

extern "C" void* fn_0240d774(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100ac7ec;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0240d7d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0240d82c(void*, void*) { return true; }

extern "C" void fn_0240d938(void*) {}

extern "C" unsigned data_104c5a8c;

extern "C" float data_104c5a90;

extern "C" float data_104c5a94;

extern "C" unsigned data_104c5a98;

extern "C" const float data_100ac7e4;

extern "C" const float data_100ac7e8;

extern "C" void fn_0240d940() {
    data_104c5a8c = 0;
    data_104c5a90 = data_100ac7e4;
    data_104c5a94 = data_100ac7e8;
    data_104c5a98 = 0x8004efu;
}

extern "C" bool fn_0240d980(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240d98c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240d998(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240d9a4(void*) { return false; }

extern "C" bool fn_0240d9ac(void*) { return false; }

extern "C" bool fn_0240d9b4(void* p) { return true; }

extern "C" bool fn_0240d9bc(void* p) { return false; }

extern "C" bool fn_0240d9c4(void* p) { return false; }

extern "C" bool fn_0240d9cc(void*) { return true; }

extern "C" void fn_0240d9d4(void*) {}

extern "C" void* fn_0240d9d8(void*, void*) { return 0; }

extern "C" int fn_0240d9e0(const void*) { return 0; }

extern "C" bool fn_0240d9e8(void*, void*, void*) { return true; }

extern "C" void* fn_0240d9f0(const void*) { return 0; }

extern "C" bool fn_0240d9f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240da0c(void*) {}

extern "C" void* fn_0240da10(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240da18(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aa7c, data_1048aa80, data_100ac790, Token,
                            data_10485ed4, data_10486d3c, data_100ac780, Token, data_10485ed0,
                            data_10486d38, data_100ac770);

extern "C" bool fn_0240da20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

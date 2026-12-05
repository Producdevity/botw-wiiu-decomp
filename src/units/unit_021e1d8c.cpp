#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0235722c(void*, const void*);

extern "C" unsigned char data_1004a8b0[];

extern "C" void* fn_021e1b94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0235722c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004a8b0;
    return storage;
}

extern "C" void fn_02357290(void* object, unsigned flags);

extern "C" void fn_021e1bf8(void* object, unsigned flags) {
    teardown::destroy<fn_02357290, 0, 0>(object, flags);
}

extern "C" unsigned data_104aaadc;

extern "C" float data_104aaae0;

extern "C" float data_104aaae4;

extern "C" unsigned data_104aaae8;

extern "C" const float data_1004a8a8;

extern "C" const float data_1004a8ac;

extern "C" void fn_021e1d8c() {
    data_104aaadc = 0;
    data_104aaae0 = data_1004a8a8;
    data_104aaae4 = data_1004a8ac;
    data_104aaae8 = 0x8004efu;
}

extern "C" bool fn_021e1dcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e1dd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e1de4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e1df0(void*) { return false; }

extern "C" bool fn_021e1df8(void*) { return false; }

extern "C" bool fn_021e1e00(void* p) { return true; }

extern "C" bool fn_021e1e08(void* p) { return false; }

extern "C" bool fn_021e1e10(void* p) { return false; }

extern "C" bool fn_021e1e18(void*) { return true; }

extern "C" void fn_021e1e20(void*) {}

extern "C" void* fn_021e1e24(void*, void*) { return 0; }

extern "C" int fn_021e1e2c(const void*) { return 0; }

extern "C" bool fn_021e1e34(void*, void*, void*) { return true; }

extern "C" void* fn_021e1e3c(const void*) { return 0; }

extern "C" bool fn_021e1e44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e1e58(void*) {}

extern "C" void* fn_021e1e5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e1e64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104887a4, data_104887a8, data_1004a878, Pointer,
                            data_10487364, data_10487368, data_1004a868, Pointer, data_1048735c,
                            data_10487360, data_1004a858, Token, data_10485ed4, data_10486d3c,
                            data_1004a848, Token, data_10485ed0, data_10486d38, data_1004a838);

extern "C" bool fn_021e1e6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

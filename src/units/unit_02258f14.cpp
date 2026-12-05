#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03261350(void*, const void*);

extern "C" unsigned char data_1006397c[];

extern "C" void* fn_02258d28(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_03261350(storage, a);
    *(const void**)((char*)storage + 12) = data_1006397c;
    *(unsigned*)((char*)storage + 136) = 0;
    return storage;
}

extern "C" bool fn_02258e10(void*, void*) { return true; }

extern "C" unsigned data_104b0728;

extern "C" float data_104b072c;

extern "C" float data_104b0730;

extern "C" unsigned data_104b0734;

extern "C" const float data_10063974;

extern "C" const float data_10063978;

extern "C" void fn_02258f14() {
    data_104b0728 = 0;
    data_104b072c = data_10063974;
    data_104b0730 = data_10063978;
    data_104b0734 = 0x8004efu;
}

extern "C" bool fn_02258f54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02258f60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02258f6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02258f78(void*) { return false; }

extern "C" bool fn_02258f80(void*) { return false; }

extern "C" bool fn_02258f88(void* p) { return true; }

extern "C" bool fn_02258f90(void* p) { return false; }

extern "C" bool fn_02258f98(void* p) { return false; }

extern "C" bool fn_02258fa0(void*) { return true; }

extern "C" void fn_02258fa8(void*) {}

extern "C" void* fn_02258fac(void*, void*) { return 0; }

extern "C" int fn_02258fb4(const void*) { return 0; }

extern "C" bool fn_02258fbc(void*, void*, void*) { return true; }

extern "C" void* fn_02258fc4(const void*) { return 0; }

extern "C" bool fn_02258fcc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02258fe0(void*) {}

extern "C" void* fn_02258fe4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02258fec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104890d0, data_104890d4, data_10063944, Pointer,
                            data_104879f8, data_104879fc, data_10063934, Pointer, data_10485ed4,
                            data_10486d3c, data_10063914, Pointer, data_10485ed0, data_10486d38,
                            data_10063904);

extern "C" bool fn_02258ff4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

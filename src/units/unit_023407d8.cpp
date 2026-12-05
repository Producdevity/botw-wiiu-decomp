#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02340144(void*, const void*);

extern "C" unsigned char data_100896a4[];

extern "C" void* fn_023406d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02340144(storage, arg);
    *(const void**)((char*)storage + 12) = data_100896a4;
    return storage;
}

extern "C" void fn_02340208(void* object, unsigned flags);

extern "C" void fn_02340734(void* object, unsigned flags) {
    teardown::destroy<fn_02340208, 0, 0>(object, flags);
}

extern "C" unsigned data_104b9b14;

extern "C" float data_104b9b18;

extern "C" float data_104b9b1c;

extern "C" unsigned data_104b9b20;

extern "C" const float data_1008969c;

extern "C" const float data_100896a0;

extern "C" void fn_023407d8() {
    data_104b9b14 = 0;
    data_104b9b18 = data_1008969c;
    data_104b9b1c = data_100896a0;
    data_104b9b20 = 0x8004efu;
}

extern "C" bool fn_02340818(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02340824(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02340830(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234083c(void*) { return false; }

extern "C" bool fn_02340844(void*) { return false; }

extern "C" bool fn_0234084c(void* p) { return true; }

extern "C" bool fn_02340854(void* p) { return false; }

extern "C" bool fn_0234085c(void* p) { return false; }

extern "C" bool fn_02340864(void*) { return true; }

extern "C" void fn_0234086c(void*) {}

extern "C" void* fn_02340870(void*, void*) { return 0; }

extern "C" int fn_02340878(const void*) { return 0; }

extern "C" bool fn_02340880(void*, void*, void*) { return true; }

extern "C" void* fn_02340888(const void*) { return 0; }

extern "C" bool fn_02340890(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023408a4(void*) {}

extern "C" void* fn_023408a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023408b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489f34, data_10489f38, data_1008968c, Pointer,
                            data_10489f2c, data_10489f30, data_1008967c, Pointer, data_10487130,
                            data_10487158, data_1008966c, Token, data_10485ed4, data_10486d3c,
                            data_1008965c, Token, data_10485ed0, data_10486d38, data_1008964c);

extern "C" bool fn_023408b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

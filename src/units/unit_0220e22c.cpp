#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022a0150(void*, const void*);

extern "C" unsigned char data_1005492c[];

extern "C" void* fn_0220e160(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_022a0150(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005492c;
    return storage;
}

extern "C" void fn_022316e4(void* object, unsigned flags);

extern "C" void fn_0220e1c4(void* object, unsigned flags) {
    teardown::destroy<fn_022316e4, 0, 0>(object, flags);
}

extern "C" unsigned data_104acab0;

extern "C" float data_104acab4;

extern "C" float data_104acab8;

extern "C" unsigned data_104acabc;

extern "C" const float data_10054924;

extern "C" const float data_10054928;

extern "C" void fn_0220e22c() {
    data_104acab0 = 0;
    data_104acab4 = data_10054924;
    data_104acab8 = data_10054928;
    data_104acabc = 0x8004efu;
}

extern "C" bool fn_0220e26c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220e278(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220e284(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220e290(void*) { return false; }

extern "C" bool fn_0220e298(void*) { return false; }

extern "C" bool fn_0220e2a0(void* p) { return true; }

extern "C" bool fn_0220e2a8(void* p) { return false; }

extern "C" bool fn_0220e2b0(void* p) { return false; }

extern "C" bool fn_0220e2b8(void*) { return true; }

extern "C" void fn_0220e2c0(void*) {}

extern "C" void* fn_0220e2c4(void*, void*) { return 0; }

extern "C" int fn_0220e2cc(const void*) { return 0; }

extern "C" bool fn_0220e2d4(void*, void*, void*) { return true; }

extern "C" void* fn_0220e2dc(const void*) { return 0; }

extern "C" bool fn_0220e2e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220e2f8(void*) {}

extern "C" void* fn_0220e2fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220e304(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488b90, data_10488b94, data_10054914, Pointer,
                            data_10487928, data_10487924, data_10054904, Pointer, data_10487920,
                            data_1048791c, data_100548f4, Token, data_10485ed4, data_10486d3c,
                            data_100548e4, Token, data_10485ed0, data_10486d38, data_100548d4);

extern "C" bool fn_0220e30c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

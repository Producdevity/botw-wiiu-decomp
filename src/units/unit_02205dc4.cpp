#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e4194(void*, const void*);

extern "C" unsigned char data_10052998[];

extern "C" void* fn_02205cf8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_021e4194(storage, arg);
    *(const void**)((char*)storage + 12) = data_10052998;
    return storage;
}

extern "C" void fn_021e4268(void* object, unsigned flags);

extern "C" void fn_02205d5c(void* object, unsigned flags) {
    teardown::destroy<fn_021e4268, 0, 0>(object, flags);
}

extern "C" unsigned data_104ac400;

extern "C" float data_104ac404;

extern "C" float data_104ac408;

extern "C" unsigned data_104ac40c;

extern "C" const float data_10052990;

extern "C" const float data_10052994;

extern "C" void fn_02205dc4() {
    data_104ac400 = 0;
    data_104ac404 = data_10052990;
    data_104ac408 = data_10052994;
    data_104ac40c = 0x8004efu;
}

extern "C" bool fn_02205e04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02205e10(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02205e1c(void*) { return false; }

extern "C" bool fn_02205e24(void*) { return false; }

extern "C" bool fn_02205e2c(void* p) { return true; }

extern "C" bool fn_02205e34(void* p) { return false; }

extern "C" bool fn_02205e3c(void* p) { return false; }

extern "C" bool fn_02205e44(void*) { return true; }

extern "C" void fn_02205e4c(void*) {}

extern "C" void* fn_02205e50(void*, void*) { return 0; }

extern "C" int fn_02205e58(const void*) { return 0; }

extern "C" bool fn_02205e60(void*, void*, void*) { return true; }

extern "C" void* fn_02205e68(const void*) { return 0; }

extern "C" bool fn_02205e70(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02205e84(void*) {}

extern "C" void* fn_02205e88(const void*, unsigned int) { return 0; }

extern "C" bool fn_02205e90(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488ac4, data_10488ac8, data_10052980, Pointer,
                            data_104887e8, data_104887e4, data_10052970, Pointer, data_10485ed4,
                            data_10486d3c, data_10052960, Pointer, data_10485ed0, data_10486d38,
                            data_10052950);

extern "C" bool fn_02205e98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

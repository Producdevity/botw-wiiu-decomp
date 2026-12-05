#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032d3558(void*, const void*);

extern "C" unsigned char data_1006fd70[];

extern "C" void* fn_0229ea50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_032d3558(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006fd70;
    return storage;
}

extern "C" void fn_032d3604(void* object, unsigned flags);

extern "C" void fn_0229eab4(void* object, unsigned flags) {
    teardown::destroy<fn_032d3604, 0, 0>(object, flags);
}

extern "C" unsigned data_104b2bdc;

extern "C" float data_104b2be0;

extern "C" float data_104b2be4;

extern "C" unsigned data_104b2be8;

extern "C" const float data_1006fd68;

extern "C" const float data_1006fd6c;

extern "C" void fn_0229edb4() {
    data_104b2bdc = 0;
    data_104b2be0 = data_1006fd68;
    data_104b2be4 = data_1006fd6c;
    data_104b2be8 = 0x8004efu;
}

extern "C" bool fn_0229edf4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229ee00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229ee0c(void*) { return false; }

extern "C" bool fn_0229ee14(void*) { return false; }

extern "C" bool fn_0229ee1c(void* p) { return true; }

extern "C" bool fn_0229ee24(void* p) { return false; }

extern "C" bool fn_0229ee2c(void* p) { return false; }

extern "C" bool fn_0229ee34(void*) { return true; }

extern "C" void fn_0229ee3c(void*) {}

extern "C" void* fn_0229ee40(void*, void*) { return 0; }

extern "C" int fn_0229ee48(const void*) { return 0; }

extern "C" bool fn_0229ee50(void*, void*, void*) { return true; }

extern "C" void* fn_0229ee58(const void*) { return 0; }

extern "C" bool fn_0229ee60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229ee74(void*) {}

extern "C" void* fn_0229ee78(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229ee80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104895b8, data_104895bc, data_1006fd38, Pointer,
                            data_104874d8, data_104874dc, data_1006fd28, Pointer, data_10485ed4,
                            data_10486d3c, data_1006fd18, Pointer, data_10485ed0, data_10486d38,
                            data_1006fd08);

extern "C" bool fn_0229ee88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

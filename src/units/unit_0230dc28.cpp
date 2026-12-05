#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0230bf9c(void*, const void*);

extern "C" unsigned char data_10081c1c[];

extern "C" void* fn_0230da08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_0230bf9c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10081c1c;
    return storage;
}

extern "C" void fn_0230c078(void* object, unsigned flags);

extern "C" void fn_0230da6c(void* object, unsigned flags) {
    teardown::destroy<fn_0230c078, 0, 0>(object, flags);
}

extern "C" unsigned data_104b6800;

extern "C" float data_104b6804;

extern "C" float data_104b6808;

extern "C" unsigned data_104b680c;

extern "C" const float data_10081c14;

extern "C" const float data_10081c18;

extern "C" void fn_0230dc28() {
    data_104b6800 = 0;
    data_104b6804 = data_10081c14;
    data_104b6808 = data_10081c18;
    data_104b680c = 0x8004efu;
}

extern "C" bool fn_0230dc68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230dc74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230dc80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230dc8c(void*) { return false; }

extern "C" bool fn_0230dc94(void*) { return false; }

extern "C" bool fn_0230dc9c(void* p) { return true; }

extern "C" bool fn_0230dca4(void* p) { return false; }

extern "C" bool fn_0230dcac(void*) { return true; }

extern "C" void fn_0230dcb4(void*) {}

extern "C" void* fn_0230dcb8(void*, void*) { return 0; }

extern "C" int fn_0230dcc0(const void*) { return 0; }

extern "C" bool fn_0230dcc8(void*, void*, void*) { return true; }

extern "C" void* fn_0230dcd0(const void*) { return 0; }

extern "C" bool fn_0230dcd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230dcec(void*) {}

extern "C" void* fn_0230dcf0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230dcf8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489c88, data_10489c8c, data_10081bec, Pointer,
                            data_10489c70, data_10489c74, data_10081bdc, Pointer, data_10485ed4,
                            data_10486d3c, data_10081bcc, Pointer, data_10485ed0, data_10486d38,
                            data_10081bbc);

extern "C" bool fn_0230dd00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

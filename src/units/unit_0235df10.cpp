#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021072d8(void* object, unsigned flags);

extern "C" void fn_0235da98(void* object, unsigned flags) {
    teardown::destroy<fn_021072d8, 0, 0>(object, flags);
}

extern "C" int fn_0210732c(void);

extern "C" int fn_0235daec(void* self) {
    char* object = (char*)self;
    if (fn_0210732c() == 0) {
        return 0;
    }
    *(char*)(object + 0x2C) = 0;
    return 1;
}

extern "C" bool fn_0235df64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235df70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235df7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235df88(void* p) { return false; }

extern "C" bool fn_0235df90(void* p) { return false; }

extern "C" bool fn_0235df98(void* p) { return true; }

extern "C" bool fn_0235dfa0(void* p) { return false; }

extern "C" bool fn_0235dfa8(void* p) { return false; }

extern "C" bool fn_0235dfb0(void* p) { return true; }

extern "C" void* fn_0235dfbc(void*, void*) { return 0; }

extern "C" int fn_0235dfc4(const void*) { return 0; }

extern "C" bool fn_0235dfcc(void* p) { return true; }

extern "C" void* fn_0235dfd4(const void*) { return 0; }

extern "C" bool fn_0235dfdc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235dff0(void*) {}

extern "C" void* fn_0235dff4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235dffc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a0bc, data_1048a0c0, data_1008e9f0, Pointer,
                            data_10487894, data_10487898, data_1008e9e0, Pointer, data_10485ed4,
                            data_10486d3c, data_1008e9d0, Pointer, data_10485ed0, data_10486d38,
                            data_1008e9c0);

extern "C" bool fn_0235e004(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

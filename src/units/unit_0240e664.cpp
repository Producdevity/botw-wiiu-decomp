#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0240dadc(void*, const void*);

extern "C" unsigned char data_100acc2c[];

extern "C" void* fn_0240e4a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_0240dadc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100acc2c;
    return storage;
}

extern "C" void fn_0240db68(void* object, unsigned flags);

extern "C" void fn_0240e508(void* object, unsigned flags) {
    teardown::destroy<fn_0240db68, 0, 0>(object, flags);
}

extern "C" bool fn_0240e6b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240e6c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240e6d0(void*) { return false; }

extern "C" bool fn_0240e6d8(void*) { return false; }

extern "C" bool fn_0240e6e0(void* p) { return true; }

extern "C" bool fn_0240e6e8(void* p) { return false; }

extern "C" bool fn_0240e6f0(void* p) { return false; }

extern "C" bool fn_0240e6f8(void*) { return true; }

extern "C" void fn_0240e700(void*) {}

extern "C" void* fn_0240e704(void*, void*) { return 0; }

extern "C" int fn_0240e70c(const void*) { return 0; }

extern "C" bool fn_0240e714(void*, void*, void*) { return true; }

extern "C" void* fn_0240e71c(const void*) { return 0; }

extern "C" bool fn_0240e724(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240e738(void*) {}

extern "C" void* fn_0240e73c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240e744(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aaa0, data_1048aa9c, data_100acc08, Pointer,
                            data_1048aa8c, data_1048aa90, data_100acbf8, Pointer, data_1048aa84,
                            data_1048aa88, data_100acbe8, Token, data_10485ed4, data_10486d3c,
                            data_100acbd8, Token, data_10485ed0, data_10486d38, data_100acbc8);

extern "C" bool fn_0240e7b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

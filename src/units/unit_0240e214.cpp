#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0240dadc(void*, const void*);

extern "C" unsigned char data_100acab8[];

extern "C" void* fn_0240e050(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_0240dadc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100acab8;
    return storage;
}

extern "C" void fn_0240db68(void* object, unsigned flags);

extern "C" void fn_0240e0b4(void* object, unsigned flags) {
    teardown::destroy<fn_0240db68, 0, 0>(object, flags);
}

extern "C" bool fn_0240e268(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240e274(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240e280(void*) { return false; }

extern "C" bool fn_0240e288(void*) { return false; }

extern "C" bool fn_0240e290(void* p) { return true; }

extern "C" bool fn_0240e298(void* p) { return false; }

extern "C" bool fn_0240e2a0(void* p) { return false; }

extern "C" bool fn_0240e2a8(void*) { return true; }

extern "C" void fn_0240e2b0(void*) {}

extern "C" void* fn_0240e2b4(void*, void*) { return 0; }

extern "C" int fn_0240e2bc(const void*) { return 0; }

extern "C" bool fn_0240e2c4(void*, void*, void*) { return true; }

extern "C" void* fn_0240e2cc(const void*) { return 0; }

extern "C" bool fn_0240e2d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240e2e8(void*) {}

extern "C" void* fn_0240e2ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240e2f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aa98, data_1048aa94, data_100aca94, Pointer,
                            data_1048aa8c, data_1048aa90, data_100aca84, Pointer, data_1048aa84,
                            data_1048aa88, data_100aca74, Token, data_10485ed4, data_10486d3c,
                            data_100aca64, Token, data_10485ed0, data_10486d38, data_100aca54);

extern "C" bool fn_0240e364(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

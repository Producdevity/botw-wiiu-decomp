#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021530e0(void*, const void*);

extern "C" unsigned char data_1002f720[];

extern "C" void* fn_02153724(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_021530e0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002f720;
    return storage;
}

extern "C" void fn_0215314c(void* object, unsigned flags);

extern "C" void fn_02153788(void* object, unsigned flags) {
    teardown::destroy<fn_0215314c, 0, 0>(object, flags);
}

extern "C" bool fn_02153b08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02153b14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02153b20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02153b2c(void*) { return false; }

extern "C" bool fn_02153b34(void*) { return false; }

extern "C" void fn_02153b40(void*) {}

extern "C" bool fn_02153b44(void* p) { return false; }

extern "C" bool fn_02153b4c(void* p) { return false; }

extern "C" bool fn_02153b54(void*) { return true; }

extern "C" void fn_02153b5c(void*) {}

extern "C" void* fn_02153b60(void*, void*) { return 0; }

extern "C" int fn_02153b68(const void*) { return 0; }

extern "C" bool fn_02153b70(void*, void*, void*) { return true; }

extern "C" void* fn_02153b78(const void*) { return 0; }

extern "C" bool fn_02153b80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02153b94(void*) {}

extern "C" void* fn_02153b98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02153ba4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487df0, data_10487df4, data_1002f6fc, Pointer,
                            data_10487de8, data_10487dec, data_1002f6ec, Pointer, data_10485ed4,
                            data_10486d3c, data_1002f6dc, Pointer, data_10485ed0, data_10486d38,
                            data_1002f6cc);

extern "C" bool fn_02153bac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

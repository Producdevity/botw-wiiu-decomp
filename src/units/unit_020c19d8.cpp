#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e7b34(void*, const void*);

extern "C" unsigned char data_10016eb8[];

extern "C" void* fn_020c13d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_021e7b34(storage, arg);
    *(const void**)((char*)storage + 12) = data_10016eb8;
    return storage;
}

extern "C" void fn_021e7c20(void* object, unsigned flags);

extern "C" void fn_020c1434(void* object, unsigned flags) {
    teardown::destroy<fn_021e7c20, 0, 0>(object, flags);
}

extern "C" bool fn_020c1a2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c1a38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c1a44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c1a50(void*) { return false; }

extern "C" bool fn_020c1a58(void*) { return false; }

extern "C" bool fn_020c1a60(void* p) { return true; }

extern "C" bool fn_020c1a68(void* p) { return false; }

extern "C" bool fn_020c1a70(void* p) { return false; }

extern "C" bool fn_020c1a78(void*) { return true; }

extern "C" void fn_020c1a80(void*) {}

extern "C" void* fn_020c1a84(void*, void*) { return 0; }

extern "C" int fn_020c1a8c(const void*) { return 0; }

extern "C" bool fn_020c1a94(void*, void*, void*) { return true; }

extern "C" void* fn_020c1a9c(const void*) { return 0; }

extern "C" bool fn_020c1aa4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c1ab8(void*) {}

extern "C" void* fn_020c1abc(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c1ac4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104873b8, data_104873b4, data_10016e84, Pointer,
                            data_1048735c, data_10487360, data_10016e74, Pointer, data_10485ed4,
                            data_10486d3c, data_10016e64, Pointer, data_10485ed0, data_10486d38,
                            data_10016e54);

extern "C" bool fn_020c1acc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

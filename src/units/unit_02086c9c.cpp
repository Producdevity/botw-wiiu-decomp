#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02086354(void*, const void*);

extern "C" unsigned char data_10010028[];

extern "C" void* fn_02086b28(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02086354(storage, arg);
    *(const void**)((char*)storage + 12) = data_10010028;
    return storage;
}

extern "C" void fn_020863b8(void* object, unsigned flags);

extern "C" void fn_02086b8c(void* object, unsigned flags) {
    teardown::destroy<fn_020863b8, 0, 0>(object, flags);
}

extern "C" bool fn_02086cf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02086cfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02086d08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02086d14(void*) { return false; }

extern "C" bool fn_02086d1c(void*) { return false; }

extern "C" bool fn_02086d24(void* p) { return true; }

extern "C" bool fn_02086d2c(void* p) { return false; }

extern "C" bool fn_02086d34(void* p) { return false; }

extern "C" bool fn_02086d3c(void*) { return true; }

extern "C" void fn_02086d44(void*) {}

extern "C" void* fn_02086d48(void*, void*) { return 0; }

extern "C" int fn_02086d50(const void*) { return 0; }

extern "C" bool fn_02086d58(void*, void*, void*) { return true; }

extern "C" void* fn_02086d60(const void*) { return 0; }

extern "C" bool fn_02086d68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02086d7c(void*) {}

extern "C" void* fn_02086d80(const void*, unsigned int) { return 0; }

extern "C" bool fn_02086d88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048709c, data_104870a0, data_1000ffe0, Pointer,
                            data_1048708c, data_10487090, data_1000ffd0, Pointer, data_10485ed4,
                            data_10486d3c, data_1000ffc0, Pointer, data_10485ed0, data_10486d38,
                            data_1000ffb0);

extern "C" bool fn_02086d90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

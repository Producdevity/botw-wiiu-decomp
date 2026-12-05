#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022df220(void*, const void*);

extern "C" unsigned char data_100a6324[];

extern "C" void* fn_023e5ae8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    fn_022df220(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a6324;
    return storage;
}

extern "C" void fn_022df2f0(void* object, unsigned flags);

extern "C" void fn_023e5b4c(void* object, unsigned flags) {
    teardown::destroy<fn_022df2f0, 0, 0>(object, flags);
}

extern "C" bool fn_023e5ddc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e5de8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e5df4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e5e00(void*) { return false; }

extern "C" bool fn_023e5e08(void*) { return false; }

extern "C" bool fn_023e5e10(void* p) { return true; }

extern "C" bool fn_023e5e18(void* p) { return false; }

extern "C" bool fn_023e5e20(void* p) { return false; }

extern "C" bool fn_023e5e28(void*) { return true; }

extern "C" void fn_023e5e30(void*) {}

extern "C" void* fn_023e5e34(void*, void*) { return 0; }

extern "C" int fn_023e5e3c(const void*) { return 0; }

extern "C" bool fn_023e5e44(void*, void*, void*) { return true; }

extern "C" void* fn_023e5e4c(const void*) { return 0; }

extern "C" bool fn_023e5e54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e5e68(void*) {}

extern "C" void* fn_023e5e6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e5e74(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a828, data_1048a82c, data_100a6300, Pointer,
                            data_10489938, data_10489934, data_100a62f0, Pointer, data_10485ed4,
                            data_10486d3c, data_100a62e0, Pointer, data_10485ed0, data_10486d38,
                            data_100a62d0);

extern "C" bool fn_023e5e7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

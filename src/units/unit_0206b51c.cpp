#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020ea474(void*, const void*);

extern "C" unsigned char data_1000b060[];

extern "C" void* fn_0206b3ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_020ea474((void*)storage, (const void*)arg);
    *(const void**)((char*)storage + 12) = data_1000b060;
    return storage;
}

extern "C" void fn_020ea5bc(void* object, unsigned flags);

extern "C" void fn_0206b410(void* object, unsigned flags) {
    teardown::destroy<fn_020ea5bc, 0, 0>(object, flags);
}

extern "C" bool fn_0206b59c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206b5a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206b5b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206b5c0(void*) { return false; }

extern "C" bool fn_0206b5c8(void*) { return true; }

extern "C" bool fn_0206b5d0(void*) { return false; }

extern "C" bool fn_0206b5d8(void*) { return false; }

extern "C" void fn_0206b5e0(void*) {}

extern "C" void* fn_0206b5e4(void*, void*) { return 0; }

extern "C" int fn_0206b5ec(const void*) { return 0; }

extern "C" bool fn_0206b5f4(void*, void*, void*) { return true; }

extern "C" void* fn_0206b5fc(const void*) { return 0; }

extern "C" bool fn_0206b604(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206b618(void*) {}

extern "C" void* fn_0206b61c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206b624(void*, const void*) { return true; }

extern "C" bool fn_0206b634(void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486d70, data_10486d74, data_1000b044, Pointer,
                            data_10486d68, data_10486d6c, data_1000b034, Pointer, data_10485ed4,
                            data_10486d3c, data_1000b024, Pointer, data_10485ed0, data_10486d38,
                            data_1000b014);

extern "C" bool fn_0206b63c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

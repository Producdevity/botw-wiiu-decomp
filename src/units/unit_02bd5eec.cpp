#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bef7f8(void*, const void*);

extern "C" unsigned char data_101ba5f8[];

extern "C" unsigned char data_101ba7e0[];

extern "C" void* fn_02bd5ac0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(324);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bef7f8(storage, a);
    *(const void**)((char*)storage + 12) = data_101ba5f8;
    *(const void**)((char*)storage + 20) = data_101ba7e0;
    *(unsigned char*)((char*)storage + 320) = 0;
    return storage;
}

extern "C" unsigned data_1050ec40;

extern "C" float data_1050ec44;

extern "C" float data_1050ec48;

extern "C" unsigned data_1050ec4c;

extern "C" const float data_101ba5f0;

extern "C" const float data_101ba5f4;

extern "C" void fn_02bd5eec() {
    data_1050ec40 = 0;
    data_1050ec44 = data_101ba5f0;
    data_1050ec48 = data_101ba5f4;
    data_1050ec4c = 0x8004efu;
}

extern "C" bool fn_02bd5fbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bd5fc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bd5fd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bd5fe0(void*) { return false; }

extern "C" bool fn_02bd5fe8(void*) { return false; }

extern "C" bool fn_02bd5ff0(void* p) { return true; }

extern "C" bool fn_02bd5ff8(void* p) { return false; }

extern "C" bool fn_02bd6000(void* p) { return false; }

extern "C" bool fn_02bd6008(void*) { return true; }

extern "C" void fn_02bd6010(void*) {}

extern "C" void* fn_02bd6014(void*, void*) { return 0; }

extern "C" int fn_02bd601c(const void*) { return 0; }

extern "C" bool fn_02bd6024(void*, void*, void*) { return true; }

extern "C" void* fn_02bd602c(const void*) { return 0; }

extern "C" bool fn_02bd6034(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bd6048(void*) {}

extern "C" void* fn_02bd604c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bd6054(void*, const void*) { return true; }

extern "C" bool fn_02bd6060(void* p) { return false; }

extern "C" bool fn_02bd6068(void* p) { return true; }

extern "C" bool fn_02bd6070(void* p) { return true; }

extern "C" bool fn_02bd607c(void* p) { return false; }

extern "C" bool fn_02bd6084(void* p) { return false; }

extern "C" int fn_02bd608c(void* p) { return -1; }

extern "C" bool fn_02bd6094(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fca4, data_104905f8, data_101ba5d0, Pointer,
                            data_1048fc90, data_104905f4, data_101ba5c0, Pointer, data_1048fbdc,
                            data_10490534, data_101ba5b0, Token, data_10485ed4, data_10486d3c,
                            data_101ba5a0, Token, data_10485ed0, data_10486d38, data_101ba590);

extern "C" bool fn_02bd609c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

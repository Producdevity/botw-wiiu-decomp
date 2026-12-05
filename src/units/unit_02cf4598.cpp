#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf3f90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf3fe4(const unsigned char*) { return false; }

extern "C" void fn_02cf3fec(void*) {}

extern "C" int data_101dcb28;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02cf3ff4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = &data_101dcb28;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" bool fn_02cf47c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf47cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf47d8(void* p) { return false; }

extern "C" bool fn_02cf47e0(void* p) { return false; }

extern "C" bool fn_02cf47e8(void* p) { return true; }

extern "C" bool fn_02cf47f0(void* p) { return true; }

extern "C" bool fn_02cf47f8(void* p) { return false; }

extern "C" bool fn_02cf4800(void* p) { return false; }

extern "C" bool fn_02cf4808(void* p) { return true; }

extern "C" void* fn_02cf4814(void*, void*) { return 0; }

extern "C" int fn_02cf481c(const void*) { return 0; }

extern "C" bool fn_02cf4824(void* p) { return true; }

extern "C" void* fn_02cf482c(const void*) { return 0; }

extern "C" bool fn_02cf4834(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf4848(void*) {}

extern "C" void* fn_02cf484c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf4a04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900b0, data_10491154, data_101dcaf8, Pointer,
                            data_1048999c, data_104899a0, data_101dcae8, Pointer, data_10487130,
                            data_10487158, data_101dcad8, Token, data_10485ed4, data_10486d3c,
                            data_101dcac8, Token, data_10485ed0, data_10486d38, data_101dcab8);

extern "C" bool fn_02cf4a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

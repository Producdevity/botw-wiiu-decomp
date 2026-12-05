#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e7b34(void*, const void*);

extern "C" unsigned char data_1008d800[];

extern "C" void* fn_0235722c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_021e7b34(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008d800;
    return storage;
}

extern "C" void fn_021e7c20(void* object, unsigned flags);

extern "C" void fn_02357290(void* object, unsigned flags) {
    teardown::destroy<fn_021e7c20, 0, 0>(object, flags);
}

extern "C" void fn_021e8108(int a0);

extern "C" void fn_02357394(int value) { fn_021e8108(value); }

extern "C" unsigned data_104bb41c;

extern "C" float data_104bb420;

extern "C" float data_104bb424;

extern "C" unsigned data_104bb428;

extern "C" const float data_1008d7f8;

extern "C" const float data_1008d7fc;

extern "C" void fn_0235739c() {
    data_104bb41c = 0;
    data_104bb420 = data_1008d7f8;
    data_104bb424 = data_1008d7fc;
    data_104bb428 = 0x8004efu;
}

extern "C" bool fn_023573dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023573e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023573f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02357400(void*) { return false; }

extern "C" bool fn_02357408(void*) { return false; }

extern "C" bool fn_02357410(void* p) { return true; }

extern "C" bool fn_02357418(void* p) { return false; }

extern "C" bool fn_02357420(void* p) { return false; }

extern "C" bool fn_02357428(void*) { return true; }

extern "C" void fn_02357430(void*) {}

extern "C" void* fn_02357434(void*, void*) { return 0; }

extern "C" int fn_0235743c(const void*) { return 0; }

extern "C" bool fn_02357444(void*, void*, void*) { return true; }

extern "C" void* fn_0235744c(const void*) { return 0; }

extern "C" bool fn_02357454(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02357468(void*) {}

extern "C" void* fn_0235746c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02357474(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487364, data_10487368, data_1008d7e8, Pointer,
                            data_1048735c, data_10487360, data_1008d7d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1008d7c8, Pointer, data_10485ed0, data_10486d38,
                            data_1008d7b8);

extern "C" bool fn_0235747c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

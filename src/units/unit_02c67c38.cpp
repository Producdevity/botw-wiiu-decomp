#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void* storage, const void* arg);

extern "C" void* fn_02b04cfc(void*);

extern "C" unsigned char data_101c95d0[];

extern "C" void* fn_02c677d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c95d0;
    fn_02b04cfc((char*)storage + 20);
    return storage;
}

extern "C" bool fn_02c67e60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c67e6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c67e78(void* p) { return false; }

extern "C" bool fn_02c67e80(void* p) { return false; }

extern "C" bool fn_02c67e88(void* p) { return true; }

extern "C" bool fn_02c67e90(void* p) { return true; }

extern "C" bool fn_02c67e9c(void* p) { return false; }

extern "C" bool fn_02c67ea4(void* p) { return false; }

extern "C" bool fn_02c67eac(void* p) { return true; }

extern "C" void* fn_02c67eb8(void*, void*) { return 0; }

extern "C" int fn_02c67ec0(const void*) { return 0; }

extern "C" bool fn_02c67ec8(void* p) { return true; }

extern "C" void* fn_02c67ed0(const void*) { return 0; }

extern "C" bool fn_02c67ed8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c67eec(void*) {}

extern "C" void* fn_02c67ef0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c67ef8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe74, data_10490ee8, data_101c9588, Pointer,
                            data_1048999c, data_104899a0, data_101c9578, Pointer, data_10487130,
                            data_10487158, data_101c9558, Token, data_10485ed4, data_10486d3c,
                            data_101c9548, Token, data_10485ed0, data_10486d38, data_101c9538);

extern "C" bool fn_02c67f00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

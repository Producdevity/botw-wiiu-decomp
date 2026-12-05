#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02cefb68(const unsigned char*) { return false; }

extern "C" bool fn_02cefb70(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dc3f0[];

extern "C" void* fn_02cefb7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dc3f0;
    return storage;
}

extern "C" bool fn_02cf0a58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf0a64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf0a70(void*) { return false; }

extern "C" bool fn_02cf0a78(void*) { return false; }

extern "C" bool fn_02cf0a80(void* p) { return true; }

extern "C" bool fn_02cf0a88(void*, void*) { return true; }

extern "C" bool fn_02cf0a94(void* p) { return false; }

extern "C" bool fn_02cf0a9c(void* p) { return false; }

extern "C" bool fn_02cf0aa4(void*) { return true; }

extern "C" void fn_02cf0aac(void*) {}

extern "C" void* fn_02cf0ab0(void*, void*) { return 0; }

extern "C" int fn_02cf0ab8(const void*) { return 0; }

extern "C" bool fn_02cf0ac0(void*, void*, void*) { return true; }

extern "C" void* fn_02cf0ac8(const void*) { return 0; }

extern "C" bool fn_02cf0ad0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf0ae4(void*) {}

extern "C" void* fn_02cf0ae8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf0af0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900a4, data_10491148, data_101dc368, Pointer,
                            data_1048999c, data_104899a0, data_101dc358, Pointer, data_10487130,
                            data_10487158, data_101dc348, Token, data_10485ed4, data_10486d3c,
                            data_101dc338, Token, data_10485ed0, data_10486d38, data_101dc328);

extern "C" bool fn_02cf0af8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

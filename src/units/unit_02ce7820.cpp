#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dafa4[];

extern "C" void* fn_02ce6e8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dafa4;
    return storage;
}

extern "C" bool fn_02ce7a48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce7a54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce7a60(void*) { return false; }

extern "C" bool fn_02ce7a68(void*) { return false; }

extern "C" bool fn_02ce7a70(void* p) { return true; }

extern "C" bool fn_02ce7a78(void*, void*) { return true; }

extern "C" bool fn_02ce7a84(void* p) { return false; }

extern "C" bool fn_02ce7a8c(void* p) { return false; }

extern "C" bool fn_02ce7a94(void*) { return true; }

extern "C" void fn_02ce7a9c(void*) {}

extern "C" void* fn_02ce7aa0(void*, void*) { return 0; }

extern "C" int fn_02ce7aa8(const void*) { return 0; }

extern "C" bool fn_02ce7ab0(void*, void*, void*) { return true; }

extern "C" void* fn_02ce7ab8(const void*) { return 0; }

extern "C" bool fn_02ce7ac0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce7ad4(void*) {}

extern "C" void* fn_02ce7ad8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce7ae0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490080, data_10491124, data_101daf5c, Pointer,
                            data_1048999c, data_104899a0, data_101daf4c, Pointer, data_10487130,
                            data_10487158, data_101daf2c, Token, data_10485ed4, data_10486d3c,
                            data_101daf1c, Token, data_10485ed0, data_10486d38, data_101daf0c);

extern "C" bool fn_02ce7ae8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

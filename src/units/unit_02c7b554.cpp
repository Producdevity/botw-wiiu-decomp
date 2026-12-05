#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cc4cc[];

extern "C" void* fn_02c7b410(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cc4cc;
    return storage;
}

extern "C" bool fn_02c7bf00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c7bf0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7bf18(void*) { return false; }

extern "C" bool fn_02c7bf20(void*) { return false; }

extern "C" bool fn_02c7bf28(void* p) { return true; }

extern "C" bool fn_02c7bf30(void*, void*) { return true; }

extern "C" bool fn_02c7bf3c(void* p) { return false; }

extern "C" bool fn_02c7bf44(void* p) { return false; }

extern "C" bool fn_02c7bf4c(void*) { return true; }

extern "C" void fn_02c7bf54(void*) {}

extern "C" void* fn_02c7bf58(void*, void*) { return 0; }

extern "C" int fn_02c7bf60(const void*) { return 0; }

extern "C" bool fn_02c7bf68(void*, void*, void*) { return true; }

extern "C" void* fn_02c7bf70(const void*) { return 0; }

extern "C" bool fn_02c7bf78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c7bf8c(void*) {}

extern "C" void* fn_02c7bf90(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c7bf98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048feb8, data_10490f54, data_101cc2bc, Pointer,
                            data_1048999c, data_104899a0, data_101cc2ac, Pointer, data_10487130,
                            data_10487158, data_101cc29c, Token, data_10485ed4, data_10486d3c,
                            data_101cc28c, Token, data_10485ed0, data_10486d38, data_101cc27c);

extern "C" bool fn_02c7bfa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

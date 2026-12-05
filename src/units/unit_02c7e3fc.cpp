#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c7dd78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c7ddcc(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cca7c[];

extern "C" void* fn_02c7ddd4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cca7c;
    return storage;
}

extern "C" bool fn_02c7e624(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c7e630(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7e63c(void*) { return false; }

extern "C" bool fn_02c7e644(void*) { return false; }

extern "C" bool fn_02c7e64c(void* p) { return true; }

extern "C" bool fn_02c7e654(void*, void*) { return true; }

extern "C" bool fn_02c7e660(void* p) { return false; }

extern "C" bool fn_02c7e668(void* p) { return false; }

extern "C" bool fn_02c7e670(void*) { return true; }

extern "C" void fn_02c7e678(void*) {}

extern "C" void* fn_02c7e67c(void*, void*) { return 0; }

extern "C" int fn_02c7e684(const void*) { return 0; }

extern "C" bool fn_02c7e68c(void*, void*, void*) { return true; }

extern "C" void* fn_02c7e694(const void*) { return 0; }

extern "C" bool fn_02c7e69c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c7e6b0(void*) {}

extern "C" void* fn_02c7e6b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c7e6bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fec4, data_10490f68, data_101cc9f8, Pointer,
                            data_1048999c, data_104899a0, data_101cc9e8, Pointer, data_10487130,
                            data_10487158, data_101cc9d8, Token, data_10485ed4, data_10486d3c,
                            data_101cc9c8, Token, data_10485ed0, data_10486d38, data_101cc9b8);

extern "C" bool fn_02c7e6c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

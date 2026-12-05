#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c92c34(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c92c88(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cf92c[];

extern "C" void* fn_02c92c90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cf92c;
    return storage;
}

extern "C" bool fn_02c92f74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c92f80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c92f8c(void*) { return false; }

extern "C" bool fn_02c92f94(void*) { return false; }

extern "C" bool fn_02c92f9c(void* p) { return true; }

extern "C" bool fn_02c92fa4(void*, void*) { return true; }

extern "C" bool fn_02c92fb0(void* p) { return false; }

extern "C" bool fn_02c92fb8(void* p) { return false; }

extern "C" bool fn_02c92fc0(void*) { return true; }

extern "C" void fn_02c92fc8(void*) {}

extern "C" void* fn_02c92fcc(void*, void*) { return 0; }

extern "C" int fn_02c92fd4(const void*) { return 0; }

extern "C" bool fn_02c92fdc(void*, void*, void*) { return true; }

extern "C" void* fn_02c92fe4(const void*) { return 0; }

extern "C" bool fn_02c92fec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c93000(void*) {}

extern "C" void* fn_02c93004(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9300c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff20, data_10490fc0, data_101cf908, Pointer,
                            data_1048999c, data_104899a0, data_101cf8f8, Pointer, data_10487130,
                            data_10487158, data_101cf8e8, Token, data_10485ed4, data_10486d3c,
                            data_101cf8d8, Token, data_10485ed0, data_10486d38, data_101cf8c8);

extern "C" bool fn_02c93014(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

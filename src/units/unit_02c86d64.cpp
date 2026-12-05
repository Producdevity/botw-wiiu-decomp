#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c86be0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c86c34(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cda40[];

extern "C" void* fn_02c86c3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cda40;
    return storage;
}

extern "C" bool fn_02c86f8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c86f98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c86fa4(void*) { return false; }

extern "C" bool fn_02c86fac(void*) { return false; }

extern "C" bool fn_02c86fb4(void* p) { return true; }

extern "C" bool fn_02c86fbc(void*, void*) { return true; }

extern "C" bool fn_02c86fc8(void* p) { return false; }

extern "C" bool fn_02c86fd0(void* p) { return false; }

extern "C" bool fn_02c86fd8(void*) { return true; }

extern "C" void fn_02c86fe0(void*) {}

extern "C" void* fn_02c86fe4(void*, void*) { return 0; }

extern "C" int fn_02c86fec(const void*) { return 0; }

extern "C" bool fn_02c86ff4(void*, void*, void*) { return true; }

extern "C" void* fn_02c86ffc(const void*) { return 0; }

extern "C" bool fn_02c87004(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c87018(void*) {}

extern "C" void* fn_02c8701c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c87024(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fee4, data_10490f88, data_101cda08, Pointer,
                            data_1048999c, data_104899a0, data_101cd9f8, Pointer, data_10487130,
                            data_10487158, data_101cd9e8, Token, data_10485ed4, data_10486d3c,
                            data_101cd9d8, Token, data_10485ed0, data_10486d38, data_101cd9c8);

extern "C" bool fn_02c8702c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca0e20(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ca0e74(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void* storage, const void* arg);

extern "C" void* fn_0378c550(void* context);

extern "C" unsigned char data_101d1c58[];

extern "C" void* fn_02ca0e7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d1c58;
    fn_0378c550((char*)storage + 20);
    return storage;
}

extern "C" bool fn_02ca152c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca1538(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca1544(void* p) { return false; }

extern "C" bool fn_02ca154c(void* p) { return false; }

extern "C" bool fn_02ca1554(void* p) { return true; }

extern "C" bool fn_02ca155c(void* p) { return true; }

extern "C" bool fn_02ca1568(void* p) { return false; }

extern "C" bool fn_02ca1570(void* p) { return false; }

extern "C" bool fn_02ca1578(void* p) { return true; }

extern "C" void* fn_02ca1584(void*, void*) { return 0; }

extern "C" int fn_02ca158c(const void*) { return 0; }

extern "C" bool fn_02ca1594(void* p) { return true; }

extern "C" void* fn_02ca159c(const void*) { return 0; }

extern "C" bool fn_02ca15a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca15b8(void*) {}

extern "C" void* fn_02ca15bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca15c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff68, data_10491008, data_101d1c10, Pointer,
                            data_1048999c, data_104899a0, data_101d1c00, Pointer, data_10487130,
                            data_10487158, data_101d1bd0, Token, data_10485ed4, data_10486d3c,
                            data_101d1bc0, Token, data_10485ed0, data_10486d38, data_101d1bb0);

extern "C" bool fn_02ca15cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

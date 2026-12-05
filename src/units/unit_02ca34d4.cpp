#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca317c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca31d0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d2214[];

extern "C" void* fn_02ca31d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d2214;
    return storage;
}

extern "C" bool fn_02ca36fc(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02ca3708(void*) { return false; }

extern "C" bool fn_02ca3710(void*) { return false; }

extern "C" bool fn_02ca3718(void* p) { return true; }

extern "C" bool fn_02ca3720(void*, void*) { return true; }

extern "C" bool fn_02ca372c(void* p) { return false; }

extern "C" bool fn_02ca3734(void* p) { return false; }

extern "C" bool fn_02ca373c(void*) { return true; }

extern "C" void fn_02ca3744(void*) {}

extern "C" void* fn_02ca3748(void*, void*) { return 0; }

extern "C" int fn_02ca3750(const void*) { return 0; }

extern "C" bool fn_02ca3758(void*, void*, void*) { return true; }

extern "C" void* fn_02ca3760(const void*) { return 0; }

extern "C" bool fn_02ca3768(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca377c(void*) {}

extern "C" void* fn_02ca3780(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca3788(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff78, data_10491018, data_101d21d8, Pointer,
                            data_1048999c, data_104899a0, data_101d21c8, Pointer, data_10487130,
                            data_10487158, data_101d21b8, Token, data_10485ed4, data_10486d3c,
                            data_101d21a8, Token, data_10485ed0, data_10486d38, data_101d2198);

extern "C" bool fn_02ca3790(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

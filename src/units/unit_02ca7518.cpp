#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca7208(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ca725c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02ca7264(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d2c04[];

extern "C" void* fn_02ca7268(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d2c04;
    return storage;
}

extern "C" bool fn_02ca7740(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca774c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca7758(void*) { return false; }

extern "C" bool fn_02ca7760(void*) { return false; }

extern "C" bool fn_02ca7768(void* p) { return true; }

extern "C" bool fn_02ca7770(void*, void*) { return true; }

extern "C" bool fn_02ca777c(void* p) { return false; }

extern "C" bool fn_02ca7784(void* p) { return false; }

extern "C" bool fn_02ca778c(void*) { return true; }

extern "C" void fn_02ca7794(void*) {}

extern "C" void* fn_02ca7798(void*, void*) { return 0; }

extern "C" int fn_02ca77a0(const void*) { return 0; }

extern "C" bool fn_02ca77a8(void*, void*, void*) { return true; }

extern "C" void* fn_02ca77b0(const void*) { return 0; }

extern "C" bool fn_02ca77b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca77cc(void*) {}

extern "C" void* fn_02ca77d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca77d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff90, data_10491030, data_101d2bc8, Pointer,
                            data_1048999c, data_104899a0, data_101d2bb8, Pointer, data_10487130,
                            data_10487158, data_101d2ba8, Token, data_10485ed4, data_10486d3c,
                            data_101d2b98, Token, data_10485ed0, data_10486d38, data_101d2b88);

extern "C" bool fn_02ca77e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf7dd0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cf7e24(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02cf7e2c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dd374[];

extern "C" void* fn_02cf7e30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dd374;
    return storage;
}

extern "C" bool fn_02cf8180(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf818c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf8198(void*) { return false; }

extern "C" bool fn_02cf81a0(void*) { return false; }

extern "C" bool fn_02cf81a8(void* p) { return true; }

extern "C" bool fn_02cf81b0(void*, void*) { return true; }

extern "C" bool fn_02cf81bc(void* p) { return false; }

extern "C" bool fn_02cf81c4(void* p) { return false; }

extern "C" bool fn_02cf81cc(void*) { return true; }

extern "C" void fn_02cf81d4(void*) {}

extern "C" void* fn_02cf81d8(void*, void*) { return 0; }

extern "C" int fn_02cf81e0(const void*) { return 0; }

extern "C" bool fn_02cf81e8(void*, void*, void*) { return true; }

extern "C" void* fn_02cf81f0(const void*) { return 0; }

extern "C" bool fn_02cf81f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf820c(void*) {}

extern "C" void* fn_02cf8210(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf8218(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900c4, data_10491168, data_101dd344, Pointer,
                            data_1048999c, data_104899a0, data_101dd334, Pointer, data_10487130,
                            data_10487158, data_101dd324, Token, data_10485ed4, data_10486d3c,
                            data_101dd314, Token, data_10485ed0, data_10486d38, data_101dd304);

extern "C" bool fn_02cf8220(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

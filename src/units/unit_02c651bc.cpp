#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c65084(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c650d8(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c8f58[];

extern "C" void* fn_02c650e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c8f58;
    return storage;
}

extern "C" void fn_02c65144(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_02c65198(char** self) {
    *(unsigned*)(*self + 2112) |= 0x8000;
    return 1;
}

extern "C" bool fn_02c651b0(void*, void*) { return true; }

extern "C" bool fn_02c653e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c653f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c653fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c65408(void*) { return false; }

extern "C" bool fn_02c65410(void*) { return false; }

extern "C" bool fn_02c65418(void* p) { return false; }

extern "C" bool fn_02c65420(void* p) { return false; }

extern "C" bool fn_02c65428(void*) { return true; }

extern "C" void fn_02c65430(void*) {}

extern "C" void* fn_02c65434(void*, void*) { return 0; }

extern "C" int fn_02c6543c(const void*) { return 0; }

extern "C" bool fn_02c65444(void*, void*, void*) { return true; }

extern "C" void* fn_02c6544c(const void*) { return 0; }

extern "C" bool fn_02c65454(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c65468(void*) {}

extern "C" void* fn_02c6546c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c65474(void*, const void*) { return true; }

extern "C" void fn_02c65480(void*) {}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe60, data_10490ed4, data_101c8f34, Pointer,
                            data_1048999c, data_104899a0, data_101c8f24, Pointer, data_10487130,
                            data_10487158, data_101c8f14, Token, data_10485ed4, data_10486d3c,
                            data_101c8f04, Token, data_10485ed0, data_10486d38, data_101c8ef4);

extern "C" bool fn_02c65484(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

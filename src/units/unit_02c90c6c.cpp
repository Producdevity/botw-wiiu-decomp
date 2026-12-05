#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c90950(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c909a4(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cf298[];

extern "C" void* fn_02c909ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cf298;
    return storage;
}

extern "C" bool fn_02c90e94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c90ea0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c90eac(void*) { return false; }

extern "C" bool fn_02c90eb4(void*) { return false; }

extern "C" bool fn_02c90ebc(void* p) { return true; }

extern "C" bool fn_02c90ec4(void*, void*) { return true; }

extern "C" bool fn_02c90ed0(void* p) { return false; }

extern "C" bool fn_02c90ed8(void* p) { return false; }

extern "C" bool fn_02c90ee0(void*) { return true; }

extern "C" void fn_02c90ee8(void*) {}

extern "C" void* fn_02c90eec(void*, void*) { return 0; }

extern "C" int fn_02c90ef4(const void*) { return 0; }

extern "C" bool fn_02c90efc(void*, void*, void*) { return true; }

extern "C" void* fn_02c90f04(const void*) { return 0; }

extern "C" bool fn_02c90f0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c90f20(void*) {}

extern "C" void* fn_02c90f24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c90f2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff10, data_10490fb0, data_101cf260, Pointer,
                            data_1048999c, data_104899a0, data_101cf250, Pointer, data_10487130,
                            data_10487158, data_101cf240, Token, data_10485ed4, data_10486d3c,
                            data_101cf230, Token, data_10485ed0, data_10486d38, data_101cf220);

extern "C" bool fn_02c90f34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

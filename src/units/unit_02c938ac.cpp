#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c93698(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c936ec(const unsigned char*) { return false; }

extern "C" void fn_02c936f4(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cfc14[];

extern "C" void* fn_02c936f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cfc14;
    return storage;
}

extern "C" bool fn_02c93ad4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c93ae0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c93aec(void*) { return false; }

extern "C" bool fn_02c93af4(void*) { return false; }

extern "C" bool fn_02c93afc(void* p) { return true; }

extern "C" bool fn_02c93b04(void*, void*) { return true; }

extern "C" bool fn_02c93b0c(void* p) { return false; }

extern "C" bool fn_02c93b14(void* p) { return false; }

extern "C" bool fn_02c93b1c(void*) { return true; }

extern "C" void fn_02c93b24(void*) {}

extern "C" void* fn_02c93b28(void*, void*) { return 0; }

extern "C" int fn_02c93b30(const void*) { return 0; }

extern "C" bool fn_02c93b38(void*, void*, void*) { return true; }

extern "C" void* fn_02c93b40(const void*) { return 0; }

extern "C" bool fn_02c93b48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c93b5c(void*) {}

extern "C" void* fn_02c93b60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c93b68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff28, data_10490fc8, data_101cfbe0, Pointer,
                            data_1048999c, data_104899a0, data_101cfbd0, Pointer, data_10487130,
                            data_10487158, data_101cfbc0, Token, data_10485ed4, data_10486d3c,
                            data_101cfbb0, Token, data_10485ed0, data_10486d38, data_101cfba0);

extern "C" bool fn_02c93b70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

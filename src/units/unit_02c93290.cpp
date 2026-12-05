#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c93154(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c931a8(const unsigned char*) { return false; }

extern "C" void fn_02c931b0(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cfa98[];

extern "C" void* fn_02c931b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cfa98;
    return storage;
}

extern "C" bool fn_02c934b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c934c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c934d0(void*) { return false; }

extern "C" bool fn_02c934d8(void*) { return false; }

extern "C" bool fn_02c934e0(void* p) { return true; }

extern "C" bool fn_02c934e8(void*, void*) { return true; }

extern "C" bool fn_02c934f4(void* p) { return false; }

extern "C" bool fn_02c934fc(void* p) { return false; }

extern "C" bool fn_02c93504(void*) { return true; }

extern "C" void fn_02c9350c(void*) {}

extern "C" void* fn_02c93510(void*, void*) { return 0; }

extern "C" int fn_02c93518(const void*) { return 0; }

extern "C" bool fn_02c93520(void*, void*, void*) { return true; }

extern "C" void* fn_02c93528(const void*) { return 0; }

extern "C" bool fn_02c93530(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c93544(void*) {}

extern "C" void* fn_02c93548(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c93550(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff24, data_10490fc4, data_101cfa74, Pointer,
                            data_1048999c, data_104899a0, data_101cfa64, Pointer, data_10487130,
                            data_10487158, data_101cfa54, Token, data_10485ed4, data_10486d3c,
                            data_101cfa44, Token, data_10485ed0, data_10486d38, data_101cfa34);

extern "C" bool fn_02c93558(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

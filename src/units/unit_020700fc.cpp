#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0206fd5c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02091988(void*, const void*);

extern "C" unsigned char data_1000bb74[];

extern "C" void* fn_0206fd60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02091988(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000bb74;
    return storage;
}

extern "C" void fn_020919f4(void* object, unsigned flags);

extern "C" void fn_0206fdc4(void* object, unsigned flags) {
    teardown::destroy<fn_020919f4, 0, 0>(object, flags);
}

extern "C" bool fn_02070324(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02070330(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207033c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02070348(void*) { return false; }

extern "C" bool fn_02070350(void*) { return false; }

extern "C" bool fn_02070358(void*) { return true; }

extern "C" bool fn_02070360(void*) { return false; }

extern "C" bool fn_02070368(void*) { return false; }

extern "C" bool fn_02070370(void*) { return true; }

extern "C" void fn_02070378(void*) {}

extern "C" void* fn_0207037c(void*, void*) { return 0; }

extern "C" int fn_02070384(const void*) { return 0; }

extern "C" bool fn_0207038c(void*, void*, void*) { return true; }

extern "C" void* fn_02070394(const void*) { return 0; }

extern "C" bool fn_0207039c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020703b0(void*) {}

extern "C" void* fn_020703b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020703bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486e1c, data_10486e20, data_1000bb18, Pointer,
                            data_10486e14, data_10486e18, data_1000bb08, Pointer, data_10485ed4,
                            data_10486d3c, data_1000baf8, Pointer, data_10485ed0, data_10486d38,
                            data_1000bae8);

extern "C" bool fn_020703c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

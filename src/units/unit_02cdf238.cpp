#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cdebf0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cdec44(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d9c60[];

extern "C" void* fn_02cdec4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d9c60;
    return storage;
}

extern "C" bool fn_02cdf460(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdf46c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdf478(void*) { return false; }

extern "C" bool fn_02cdf480(void*) { return false; }

extern "C" bool fn_02cdf488(void* p) { return true; }

extern "C" bool fn_02cdf490(void*, void*) { return true; }

extern "C" bool fn_02cdf49c(void* p) { return false; }

extern "C" bool fn_02cdf4a4(void* p) { return false; }

extern "C" bool fn_02cdf4ac(void*) { return true; }

extern "C" void fn_02cdf4b4(void*) {}

extern "C" void* fn_02cdf4b8(void*, void*) { return 0; }

extern "C" int fn_02cdf4c0(const void*) { return 0; }

extern "C" bool fn_02cdf4c8(void*, void*, void*) { return true; }

extern "C" void* fn_02cdf4d0(const void*) { return 0; }

extern "C" bool fn_02cdf4d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdf4ec(void*) {}

extern "C" void* fn_02cdf4f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdf4f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490054, data_104910f0, data_101d9c04, Pointer,
                            data_1048999c, data_104899a0, data_101d9bf4, Pointer, data_10487130,
                            data_10487158, data_101d9be4, Token, data_10485ed4, data_10486d3c,
                            data_101d9bd4, Token, data_10485ed0, data_10486d38, data_101d9bc4);

extern "C" bool fn_02cdf500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

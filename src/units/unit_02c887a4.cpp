#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c8716c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c871c0(const unsigned char*) { return false; }

extern "C" void fn_02c871c8(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cdc48[];

extern "C" void* fn_02c871cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cdc48;
    return storage;
}

extern "C" bool fn_02c889cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c889d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c889e4(void*) { return false; }

extern "C" bool fn_02c889ec(void*) { return false; }

extern "C" bool fn_02c889f4(void* p) { return true; }

extern "C" bool fn_02c889fc(void*, void*) { return true; }

extern "C" bool fn_02c88a08(void* p) { return false; }

extern "C" bool fn_02c88a10(void* p) { return false; }

extern "C" bool fn_02c88a18(void*) { return true; }

extern "C" void fn_02c88a20(void*) {}

extern "C" void* fn_02c88a24(void*, void*) { return 0; }

extern "C" int fn_02c88a2c(const void*) { return 0; }

extern "C" bool fn_02c88a34(void*, void*, void*) { return true; }

extern "C" void* fn_02c88a3c(const void*) { return 0; }

extern "C" bool fn_02c88a44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c88a58(void*) {}

extern "C" void* fn_02c88a5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c88a64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fee8, data_10490f8c, data_101cdb88, Pointer,
                            data_1048999c, data_104899a0, data_101cdb78, Pointer, data_10487130,
                            data_10487158, data_101cdb68, Token, data_10485ed4, data_10486d3c,
                            data_101cdb58, Token, data_10485ed0, data_10486d38, data_101cdb48);

extern "C" bool fn_02c88a6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

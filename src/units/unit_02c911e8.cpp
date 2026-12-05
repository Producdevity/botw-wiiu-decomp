#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c91074(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c910c8(const unsigned char*) { return false; }

extern "C" void fn_02c910d0(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cf414[];

extern "C" void* fn_02c910d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cf414;
    return storage;
}

extern "C" bool fn_02c91410(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c9141c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c91428(void*) { return false; }

extern "C" bool fn_02c91430(void*) { return false; }

extern "C" bool fn_02c91438(void* p) { return true; }

extern "C" bool fn_02c91440(void*, void*) { return true; }

extern "C" bool fn_02c9144c(void* p) { return false; }

extern "C" bool fn_02c91454(void* p) { return false; }

extern "C" bool fn_02c9145c(void*) { return true; }

extern "C" void fn_02c91464(void*) {}

extern "C" void* fn_02c91468(void*, void*) { return 0; }

extern "C" int fn_02c91470(const void*) { return 0; }

extern "C" bool fn_02c91478(void*, void*, void*) { return true; }

extern "C" void* fn_02c91480(const void*) { return 0; }

extern "C" bool fn_02c91488(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c9149c(void*) {}

extern "C" void* fn_02c914a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c914a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff14, data_10490fb4, data_101cf3e0, Pointer,
                            data_1048999c, data_104899a0, data_101cf3d0, Pointer, data_10487130,
                            data_10487158, data_101cf3c0, Token, data_10485ed4, data_10486d3c,
                            data_101cf3b0, Token, data_10485ed0, data_10486d38, data_101cf3a0);

extern "C" bool fn_02c914b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

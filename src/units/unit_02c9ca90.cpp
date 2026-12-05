#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9c924(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c9c978(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d1190[];

extern "C" void* fn_02c9c980(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d1190;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_02c9ccb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c9ccc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c9ccd0(void*) { return false; }

extern "C" bool fn_02c9ccd8(void*) { return false; }

extern "C" bool fn_02c9cce0(void* p) { return true; }

extern "C" bool fn_02c9cce8(void*, void*) { return true; }

extern "C" bool fn_02c9ccf4(void* p) { return false; }

extern "C" bool fn_02c9ccfc(void* p) { return false; }

extern "C" bool fn_02c9cd04(void*) { return true; }

extern "C" void fn_02c9cd0c(void*) {}

extern "C" void* fn_02c9cd10(void*, void*) { return 0; }

extern "C" int fn_02c9cd18(const void*) { return 0; }

extern "C" bool fn_02c9cd20(void*, void*, void*) { return true; }

extern "C" void* fn_02c9cd28(const void*) { return 0; }

extern "C" bool fn_02c9cd30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c9cd44(void*) {}

extern "C" void* fn_02c9cd48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9cd50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff54, data_10490ff4, data_101d116c, Pointer,
                            data_1048999c, data_104899a0, data_101d115c, Pointer, data_10487130,
                            data_10487158, data_101d114c, Token, data_10485ed4, data_10486d3c,
                            data_101d113c, Token, data_10485ed0, data_10486d38, data_101d112c);

extern "C" bool fn_02c9cd58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

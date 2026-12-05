#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c6f694(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c6f6e8(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101ca848[];

extern "C" void* fn_02c6f6f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101ca848;
    return storage;
}

extern "C" bool fn_02c6fbac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c6fbb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6fbc4(void*) { return false; }

extern "C" bool fn_02c6fbcc(void*) { return false; }

extern "C" bool fn_02c6fbd4(void* p) { return true; }

extern "C" bool fn_02c6fbdc(void*, void*) { return true; }

extern "C" bool fn_02c6fbe8(void* p) { return false; }

extern "C" bool fn_02c6fbf0(void* p) { return false; }

extern "C" bool fn_02c6fbf8(void*) { return true; }

extern "C" void fn_02c6fc00(void*) {}

extern "C" void* fn_02c6fc04(void*, void*) { return 0; }

extern "C" int fn_02c6fc0c(const void*) { return 0; }

extern "C" bool fn_02c6fc14(void*, void*, void*) { return true; }

extern "C" void* fn_02c6fc1c(const void*) { return 0; }

extern "C" bool fn_02c6fc24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6fc38(void*) {}

extern "C" void* fn_02c6fc3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6fc44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe98, data_10490f0c, data_101ca7fc, Pointer,
                            data_1048999c, data_104899a0, data_101ca7ec, Pointer, data_10487130,
                            data_10487158, data_101ca7dc, Token, data_10485ed4, data_10486d3c,
                            data_101ca7cc, Token, data_10485ed0, data_10486d38, data_101ca7bc);

extern "C" bool fn_02c6fc4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

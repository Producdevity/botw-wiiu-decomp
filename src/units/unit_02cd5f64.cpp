#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd5d04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d8944[];

extern "C" void* fn_02cd5d58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d8944;
    return storage;
}

extern "C" bool fn_02cd61b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd61c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd61d0(void*) { return false; }

extern "C" bool fn_02cd61d8(void*) { return false; }

extern "C" bool fn_02cd61e0(void* p) { return true; }

extern "C" bool fn_02cd61e8(void*, void*) { return true; }

extern "C" bool fn_02cd61f4(void* p) { return false; }

extern "C" bool fn_02cd61fc(void* p) { return false; }

extern "C" bool fn_02cd6204(void*) { return true; }

extern "C" void fn_02cd620c(void*) {}

extern "C" void* fn_02cd6210(void*, void*) { return 0; }

extern "C" int fn_02cd6218(const void*) { return 0; }

extern "C" bool fn_02cd6220(void*, void*, void*) { return true; }

extern "C" void* fn_02cd6228(const void*) { return 0; }

extern "C" bool fn_02cd6230(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd6244(void*) {}

extern "C" void* fn_02cd6248(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd6250(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490024, data_104910c4, data_101d8900, Pointer,
                            data_1048999c, data_104899a0, data_101d88f0, Pointer, data_10487130,
                            data_10487158, data_101d88e0, Token, data_10485ed4, data_10486d3c,
                            data_101d88d0, Token, data_10485ed0, data_10486d38, data_101d88c0);

extern "C" bool fn_02cd6258(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

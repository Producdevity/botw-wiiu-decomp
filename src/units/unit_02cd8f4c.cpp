#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd7c48(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cd7c9c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d8eb8[];

extern "C" void* fn_02cd7ca4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d8eb8;
    return storage;
}

extern "C" bool fn_02cd9174(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd9180(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd918c(void*) { return false; }

extern "C" bool fn_02cd9194(void*) { return false; }

extern "C" bool fn_02cd919c(void* p) { return true; }

extern "C" bool fn_02cd91a4(void*, void*) { return true; }

extern "C" bool fn_02cd91b0(void* p) { return false; }

extern "C" bool fn_02cd91b8(void* p) { return false; }

extern "C" bool fn_02cd91c0(void*) { return true; }

extern "C" void fn_02cd91c8(void*) {}

extern "C" void* fn_02cd91cc(void*, void*) { return 0; }

extern "C" int fn_02cd91d4(const void*) { return 0; }

extern "C" bool fn_02cd91dc(void*, void*, void*) { return true; }

extern "C" void* fn_02cd91e4(const void*) { return 0; }

extern "C" bool fn_02cd91ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd9200(void*) {}

extern "C" void* fn_02cd9204(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd920c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490034, data_104910d0, data_101d8e00, Pointer,
                            data_1048999c, data_104899a0, data_101d8df0, Pointer, data_10487130,
                            data_10487158, data_101d8de0, Token, data_10485ed4, data_10486d3c,
                            data_101d8dd0, Token, data_10485ed0, data_10486d38, data_101d8dc0);

extern "C" bool fn_02cd9214(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

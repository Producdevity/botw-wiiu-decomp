#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ccfca8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ccfcfc(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d79a8[];

extern "C" void* fn_02ccfd04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d79a8;
    return storage;
}

extern "C" bool fn_02cd0058(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd0064(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd0070(void*) { return false; }

extern "C" bool fn_02cd0078(void*) { return false; }

extern "C" bool fn_02cd0080(void* p) { return true; }

extern "C" bool fn_02cd0088(void*, void*) { return true; }

extern "C" bool fn_02cd0094(void* p) { return false; }

extern "C" bool fn_02cd009c(void* p) { return false; }

extern "C" bool fn_02cd00a4(void*) { return true; }

extern "C" void fn_02cd00ac(void*) {}

extern "C" void* fn_02cd00b0(void*, void*) { return 0; }

extern "C" int fn_02cd00b8(const void*) { return 0; }

extern "C" bool fn_02cd00c0(void*, void*, void*) { return true; }

extern "C" void* fn_02cd00c8(const void*) { return 0; }

extern "C" bool fn_02cd00d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd00e4(void*) {}

extern "C" void* fn_02cd00e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd00f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490000, data_104910a0, data_101d7974, Pointer,
                            data_1048999c, data_104899a0, data_101d7964, Pointer, data_10487130,
                            data_10487158, data_101d7954, Token, data_10485ed4, data_10486d3c,
                            data_101d7944, Token, data_10485ed0, data_10486d38, data_101d7934);

extern "C" bool fn_02cd00f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

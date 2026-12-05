#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca6a18(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca6a6c(void* p) { return true; }

extern "C" void fn_02ca6a74(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d2a80[];

extern "C" void* fn_02ca6a78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d2a80;
    return storage;
}

extern "C" bool fn_02ca7028(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca7034(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca7040(void*) { return false; }

extern "C" bool fn_02ca7048(void*) { return false; }

extern "C" bool fn_02ca7050(void* p) { return true; }

extern "C" bool fn_02ca7058(void*, void*) { return true; }

extern "C" bool fn_02ca7064(void* p) { return false; }

extern "C" bool fn_02ca706c(void* p) { return false; }

extern "C" bool fn_02ca7074(void*) { return true; }

extern "C" void fn_02ca707c(void*) {}

extern "C" void* fn_02ca7080(void*, void*) { return 0; }

extern "C" int fn_02ca7088(const void*) { return 0; }

extern "C" bool fn_02ca7090(void*, void*, void*) { return true; }

extern "C" void* fn_02ca7098(const void*) { return 0; }

extern "C" bool fn_02ca70a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca70b4(void*) {}

extern "C" void* fn_02ca70b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca70c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff8c, data_1049102c, data_101d2a40, Pointer,
                            data_1048999c, data_104899a0, data_101d2a30, Pointer, data_10487130,
                            data_10487158, data_101d2a20, Token, data_10485ed4, data_10486d3c,
                            data_101d2a10, Token, data_10485ed0, data_10486d38, data_101d2a00);

extern "C" bool fn_02ca70c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

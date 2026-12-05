#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca38d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca3924(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d23a4[];

extern "C" void* fn_02ca392c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d23a4;
    return storage;
}

extern "C" bool fn_02ca4098(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca40a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca40b0(void*) { return false; }

extern "C" bool fn_02ca40b8(void*) { return false; }

extern "C" bool fn_02ca40c0(void* p) { return true; }

extern "C" bool fn_02ca40c8(void*, void*) { return true; }

extern "C" bool fn_02ca40d4(void* p) { return false; }

extern "C" bool fn_02ca40dc(void* p) { return false; }

extern "C" bool fn_02ca40e4(void*) { return true; }

extern "C" void fn_02ca40ec(void*) {}

extern "C" void* fn_02ca40f0(void*, void*) { return 0; }

extern "C" int fn_02ca40f8(const void*) { return 0; }

extern "C" bool fn_02ca4100(void*, void*, void*) { return true; }

extern "C" void* fn_02ca4108(const void*) { return 0; }

extern "C" bool fn_02ca4110(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca4124(void*) {}

extern "C" void* fn_02ca4128(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca4130(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff7c, data_1049101c, data_101d2360, Pointer,
                            data_1048999c, data_104899a0, data_101d2350, Pointer, data_10487130,
                            data_10487158, data_101d2340, Token, data_10485ed4, data_10486d3c,
                            data_101d2330, Token, data_10485ed0, data_10486d38, data_101d2320);

extern "C" bool fn_02ca4138(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

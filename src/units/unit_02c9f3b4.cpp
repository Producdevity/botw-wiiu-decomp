#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9e408(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c9e45c(void* p) { return true; }

extern "C" bool fn_02c9fd60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c9fd6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c9fd78(void* p) { return false; }

extern "C" bool fn_02c9fd80(void* p) { return false; }

extern "C" bool fn_02c9fd88(void* p) { return true; }

extern "C" bool fn_02c9fd90(void* p) { return true; }

extern "C" bool fn_02c9fd98(void* p) { return false; }

extern "C" bool fn_02c9fda0(void* p) { return false; }

extern "C" bool fn_02c9fda8(void* p) { return true; }

extern "C" void* fn_02c9fdb4(void*, void*) { return 0; }

extern "C" int fn_02c9fdbc(const void*) { return 0; }

extern "C" bool fn_02c9fdc4(void* p) { return true; }

extern "C" void* fn_02c9fdcc(const void*) { return 0; }

extern "C" bool fn_02c9fdd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c9fde8(void*) {}

extern "C" void* fn_02c9fdec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9fdf4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff5c, data_10490ffc, data_101d1514, Pointer,
                            data_1048999c, data_104899a0, data_101d1504, Pointer, data_10487130,
                            data_10487158, data_101d14e4, Token, data_10485ed4, data_10486d3c,
                            data_101d14d4, Token, data_10485ed0, data_10486d38, data_101d14c4);

extern "C" bool fn_02c9fe0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02bc1754(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1057f3c4[];

extern "C" void* fn_02bc2238() { return data_1057f3c4; }

extern "C" bool fn_02bc2314(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc2320(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc232c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc2338(void* p) { return false; }

extern "C" bool fn_02bc2340(void* p) { return false; }

extern "C" bool fn_02bc2348(void* p) { return true; }

extern "C" bool fn_02bc2350(void* p) { return false; }

extern "C" bool fn_02bc2358(void* p) { return false; }

extern "C" bool fn_02bc2360(void* p) { return true; }

extern "C" void* fn_02bc236c(void*, void*) { return 0; }

extern "C" int fn_02bc2374(const void*) { return 0; }

extern "C" bool fn_02bc237c(void* p) { return true; }

extern "C" void* fn_02bc2384(const void*) { return 0; }

extern "C" bool fn_02bc238c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc23a0(void*) {}

extern "C" void* fn_02bc23a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc23ac(void*, const void*) { return true; }

extern "C" bool fn_02bc23b4(void* p) { return true; }

extern "C" bool fn_02bc23bc(void* p) { return true; }

extern "C" bool fn_02bc23cc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc58, data_104905bc, data_101b7ee8, Pointer,
                            data_1048fbf8, data_10490558, data_101b7ed8, Pointer, data_1048fbdc,
                            data_10490534, data_101b7ec8, Token, data_10485ed4, data_10486d3c,
                            data_101b7eb8, Token, data_10485ed0, data_10486d38, data_101b7ea8);

extern "C" bool fn_02bc23d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02bc2518(void* p) { return true; }

extern "C" const float data_101b7ef8;

extern "C" float fn_02bc2528(void* p) { return data_101b7ef8; }

extern "C" float fn_02bc2534(void* p) { return data_101b7ef8; }

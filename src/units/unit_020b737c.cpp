#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020ba87c(void* object, unsigned flags);

extern "C" void fn_020b602c(void* object, unsigned flags) {
    teardown::destroy<fn_020ba87c, 0, 0>(object, flags);
}

extern "C" const float data_1049d194[];

extern "C" const float data_1049d1a0[];

extern "C" void fn_020b729c(int, float* first, float* second) {
    first[0] = data_1049d194[0];
    first[1] = data_1049d194[1];
    first[2] = data_1049d194[2];
    second[0] = data_1049d1a0[0];
    second[1] = data_1049d1a0[1];
    second[2] = data_1049d1a0[2];
}

extern "C" bool fn_020b7400(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b740c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b7418(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b7424(void* p) { return false; }

extern "C" bool fn_020b742c(void* p) { return false; }

extern "C" bool fn_020b7434(void* p) { return true; }

extern "C" bool fn_020b743c(void* p) { return false; }

extern "C" bool fn_020b7444(void* p) { return true; }

extern "C" void* fn_020b7450(void*, void*) { return 0; }

extern "C" int fn_020b7458(const void*) { return 0; }

extern "C" bool fn_020b7460(void* p) { return true; }

extern "C" void* fn_020b7468(const void*) { return 0; }

extern "C" bool fn_020b7470(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b7484(void*) {}

extern "C" void* fn_020b7488(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b7490(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104872d8, data_104872d4, data_1001565c, Pointer,
                            data_104872d0, data_104872cc, data_1001564c, Pointer, data_10485ed4,
                            data_10486d3c, data_1001563c, Pointer, data_10485ed0, data_10486d38,
                            data_1001562c);

extern "C" bool fn_020b7498(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

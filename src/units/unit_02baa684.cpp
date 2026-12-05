#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02baa940(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02baa94c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02baa958(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02baa964(void* p) { return false; }

extern "C" bool fn_02baa96c(void* p) { return false; }

extern "C" bool fn_02baa974(void* p) { return true; }

extern "C" bool fn_02baa97c(void* p) { return false; }

extern "C" bool fn_02baa984(void* p) { return false; }

extern "C" bool fn_02baa98c(void* p) { return true; }

extern "C" void* fn_02baa998(void*, void*) { return 0; }

extern "C" int fn_02baa9a0(const void*) { return 0; }

extern "C" bool fn_02baa9a8(void* p) { return true; }

extern "C" void* fn_02baa9b0(const void*) { return 0; }

extern "C" bool fn_02baa9b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02baa9cc(void*) {}

extern "C" void* fn_02baa9d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02baa9d8(void*, const void*) { return true; }

extern "C" bool fn_02baa9e0(void* p) { return true; }

extern "C" bool fn_02baa9e8(void* p) { return true; }

extern "C" bool fn_02baa9f4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc1c, data_10490580, data_101b57c8, Pointer,
                            data_1048fbf8, data_10490558, data_101b57b8, Pointer, data_1048fbdc,
                            data_10490534, data_101b57a8, Token, data_10485ed4, data_10486d3c,
                            data_101b5798, Token, data_10485ed0, data_10486d38, data_101b5788);

extern "C" bool fn_02baa9fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

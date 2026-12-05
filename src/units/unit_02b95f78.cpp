#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02b96224(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b96230(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b9623c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b96248(void* p) { return false; }

extern "C" bool fn_02b96250(void* p) { return false; }

extern "C" bool fn_02b96258(void* p) { return true; }

extern "C" bool fn_02b96260(void* p) { return false; }

extern "C" bool fn_02b96268(void* p) { return false; }

extern "C" bool fn_02b96270(void* p) { return true; }

extern "C" void* fn_02b9627c(void*, void*) { return 0; }

extern "C" int fn_02b96284(const void*) { return 0; }

extern "C" bool fn_02b9628c(void* p) { return true; }

extern "C" void* fn_02b96294(const void*) { return 0; }

extern "C" bool fn_02b9629c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b962b0(void*) {}

extern "C" void* fn_02b962b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b962bc(void*, const void*) { return true; }

extern "C" bool fn_02b962c4(void* p) { return true; }

extern "C" bool fn_02b962cc(void* p) { return false; }

extern "C" bool fn_02b962d4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbe8, data_10490540, data_101b2ce4, Pointer,
                            data_1048fbdc, data_10490534, data_101b2cd4, Pointer, data_10485ed4,
                            data_10486d3c, data_101b2cb4, Pointer, data_10485ed0, data_10486d38,
                            data_101b2ca4);

extern "C" bool fn_02b962dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

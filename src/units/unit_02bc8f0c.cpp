#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02bc8f04(void* p) { return true; }

extern "C" bool fn_02bc9940(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bc9984(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bc99c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc99d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc99e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc99ec(void* p) { return false; }

extern "C" bool fn_02bc99f4(void* p) { return false; }

extern "C" bool fn_02bc99fc(void* p) { return true; }

extern "C" bool fn_02bc9a04(void* p) { return false; }

extern "C" bool fn_02bc9a0c(void* p) { return false; }

extern "C" bool fn_02bc9a14(void* p) { return true; }

extern "C" void* fn_02bc9a20(void*, void*) { return 0; }

extern "C" int fn_02bc9a28(const void*) { return 0; }

extern "C" bool fn_02bc9a30(void* p) { return true; }

extern "C" void* fn_02bc9a38(const void*) { return 0; }

extern "C" bool fn_02bc9a40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc9a54(void*) {}

extern "C" void* fn_02bc9a58(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc9d80(void*, const void*) { return true; }

extern "C" bool fn_02bc9d88(void* p) { return true; }

extern "C" bool fn_02bc9d90(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc6c, data_104905d0, data_101b8aa4, Pointer,
                            data_1048fbf8, data_10490558, data_101b8a94, Pointer, data_1048fbdc,
                            data_10490534, data_101b8a84, Token, data_10485ed4, data_10486d3c,
                            data_101b8a64, Token, data_10485ed0, data_10486d38, data_101b8a54);

extern "C" bool fn_02bc9d9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020c2664(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020c26a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c26b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c26c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c26cc(void* p) { return false; }

extern "C" bool fn_020c26d4(void* p) { return false; }

extern "C" bool fn_020c26dc(void* p) { return true; }

extern "C" bool fn_020c26e4(void* p) { return false; }

extern "C" bool fn_020c26ec(void* p) { return false; }

extern "C" bool fn_020c26f4(void* p) { return true; }

extern "C" void* fn_020c2700(void*, void*) { return 0; }

extern "C" int fn_020c2708(const void*) { return 0; }

extern "C" bool fn_020c2710(void* p) { return true; }

extern "C" void* fn_020c2718(const void*) { return 0; }

extern "C" bool fn_020c2720(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c2734(void*) {}

extern "C" void* fn_020c2738(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c28d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104873c0, data_104873bc, data_10016ff0, Pointer,
                            data_1048735c, data_10487360, data_10016fe0, Pointer, data_10485ed4,
                            data_10486d3c, data_10016fd0, Pointer, data_10485ed0, data_10486d38,
                            data_10016fc0);

extern "C" bool fn_020c28d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020c56c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020c5708(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c5714(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c5720(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c572c(void* p) { return false; }

extern "C" bool fn_020c5734(void* p) { return false; }

extern "C" bool fn_020c573c(void* p) { return true; }

extern "C" bool fn_020c5744(void* p) { return false; }

extern "C" bool fn_020c574c(void* p) { return false; }

extern "C" bool fn_020c5754(void* p) { return true; }

extern "C" void* fn_020c5760(void*, void*) { return 0; }

extern "C" int fn_020c5768(const void*) { return 0; }

extern "C" bool fn_020c5770(void* p) { return true; }

extern "C" void* fn_020c5778(const void*) { return 0; }

extern "C" bool fn_020c5780(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c5794(void*) {}

extern "C" void* fn_020c5798(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c5930(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104874a4, data_104874a0, data_10017858, Pointer,
                            data_1048735c, data_10487360, data_10017848, Pointer, data_10485ed4,
                            data_10486d3c, data_10017838, Pointer, data_10485ed0, data_10486d38,
                            data_10017828);

extern "C" bool fn_020c5938(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0213501c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02135060(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213506c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02135078(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02135084(void* p) { return false; }

extern "C" bool fn_0213508c(void* p) { return false; }

extern "C" bool fn_02135094(void* p) { return true; }

extern "C" bool fn_0213509c(void* p) { return true; }

extern "C" bool fn_021350a4(void* p) { return false; }

extern "C" bool fn_021350ac(void* p) { return false; }

extern "C" bool fn_021350b4(void* p) { return true; }

extern "C" void* fn_021350c0(void*, void*) { return 0; }

extern "C" int fn_021350c8(const void*) { return 0; }

extern "C" bool fn_021350d0(void* p) { return true; }

extern "C" void* fn_021350d8(const void*) { return 0; }

extern "C" bool fn_021350e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021350f4(void*) {}

extern "C" void* fn_021350f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02135290(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487b74, data_10487b70, data_10029788, Pointer,
                            data_10487130, data_10487158, data_10029778, Pointer, data_10485ed4,
                            data_10486d3c, data_10029758, Pointer, data_10485ed0, data_10486d38,
                            data_10029748);

extern "C" bool fn_02135298(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

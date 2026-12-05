#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02411190(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024111d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024111e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024111ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024111f8(void* p) { return false; }

extern "C" bool fn_02411200(void* p) { return false; }

extern "C" bool fn_02411208(void* p) { return true; }

extern "C" bool fn_02411210(void* p) { return false; }

extern "C" bool fn_02411218(void* p) { return false; }

extern "C" bool fn_02411220(void* p) { return true; }

extern "C" void* fn_0241122c(void*, void*) { return 0; }

extern "C" int fn_02411234(const void*) { return 0; }

extern "C" bool fn_0241123c(void* p) { return true; }

extern "C" void* fn_02411244(const void*) { return 0; }

extern "C" bool fn_0241124c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02411260(void*) {}

extern "C" void* fn_02411264(const void*, unsigned int) { return 0; }

extern "C" bool fn_024113fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489f20, data_10489f1c, data_100ad400, Pointer,
                            data_104875b8, data_104875bc, data_100ad3f0, Pointer, data_10485ed4,
                            data_10486d3c, data_100ad3e0, Pointer, data_10485ed0, data_10486d38,
                            data_100ad3d0);

extern "C" bool fn_02411404(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022f9f80(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022f9fc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f9fd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f9fdc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f9fe8(void* p) { return false; }

extern "C" bool fn_022f9ff0(void* p) { return false; }

extern "C" bool fn_022f9ff8(void* p) { return true; }

extern "C" bool fn_022fa000(void* p) { return true; }

extern "C" bool fn_022fa008(void* p) { return false; }

extern "C" bool fn_022fa010(void* p) { return false; }

extern "C" bool fn_022fa018(void* p) { return true; }

extern "C" void* fn_022fa024(void*, void*) { return 0; }

extern "C" int fn_022fa02c(const void*) { return 0; }

extern "C" bool fn_022fa034(void* p) { return true; }

extern "C" void* fn_022fa03c(const void*) { return 0; }

extern "C" bool fn_022fa044(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022fa058(void*) {}

extern "C" void* fn_022fa05c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022fa1f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487160, data_1048715c, data_1007ccc8, Pointer,
                            data_10487130, data_10487158, data_1007ccb8, Pointer, data_10485ed4,
                            data_10486d3c, data_1007cca8, Pointer, data_10485ed0, data_10486d38,
                            data_1007cc98);

extern "C" bool fn_022fa1fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

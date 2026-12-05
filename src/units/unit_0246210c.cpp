#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02461168(void* object, unsigned flags);

extern "C" void fn_02461c4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02461168, 0, 0>(object, release_flags);
}

extern "C" bool fn_02462160(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024621a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024621b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024621bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024621c8(void* p) { return false; }

extern "C" bool fn_024621d0(void* p) { return false; }

extern "C" bool fn_024621d8(void* p) { return true; }

extern "C" bool fn_024621e0(void* p) { return false; }

extern "C" bool fn_024621e8(void* p) { return false; }

extern "C" bool fn_024621f0(void* p) { return true; }

extern "C" void* fn_024621fc(void*, void*) { return 0; }

extern "C" int fn_02462204(const void*) { return 0; }

extern "C" bool fn_0246220c(void* p) { return true; }

extern "C" void* fn_02462214(const void*) { return 0; }

extern "C" bool fn_0246221c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02462230(void*) {}

extern "C" void* fn_02462234(const void*, unsigned int) { return 0; }

extern "C" bool fn_024623cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048afb4, data_1048afb0, data_100bc074, Pointer,
                            data_1048afa8, data_1048afac, data_100bc064, Pointer, data_10485ed4,
                            data_10486d3c, data_100bc054, Pointer, data_10485ed0, data_10486d38,
                            data_100bc044);

extern "C" bool fn_024623d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

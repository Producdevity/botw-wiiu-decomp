#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023b0550(void* context);

extern "C" void fn_023b0610(void* context);

extern "C" void fn_023b0770(void* context) {
    __schedule_barrier();
    fn_023b0550(context);
    fn_023b0610(context);
}

extern "C" bool fn_023b09cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023b0a10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b0a1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b0a28(void* p) { return false; }

extern "C" bool fn_023b0a30(void* p) { return false; }

extern "C" bool fn_023b0a38(void* p) { return true; }

extern "C" bool fn_023b0a40(void* p) { return true; }

extern "C" bool fn_023b0a4c(void* p) { return false; }

extern "C" bool fn_023b0a54(void* p) { return false; }

extern "C" bool fn_023b0a5c(void* p) { return true; }

extern "C" void* fn_023b0a68(void*, void*) { return 0; }

extern "C" int fn_023b0a70(const void*) { return 0; }

extern "C" bool fn_023b0a78(void* p) { return true; }

extern "C" void* fn_023b0a80(const void*) { return 0; }

extern "C" bool fn_023b0a88(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b0a9c(void*) {}

extern "C" void* fn_023b0aa0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b0c38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104872b4, data_104872b8, data_1009d9f8, Pointer,
                            data_10487130, data_10487158, data_1009d9e8, Pointer, data_10485ed4,
                            data_10486d3c, data_1009d9d8, Pointer, data_10485ed0, data_10486d38,
                            data_1009d9c8);

extern "C" bool fn_023b0c40(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02438a84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02438ac8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02438ad4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02438ae0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02438aec(void* p) { return false; }

extern "C" bool fn_02438af4(void* p) { return false; }

extern "C" bool fn_02438afc(void* p) { return true; }

extern "C" bool fn_02438b04(void* p) { return true; }

extern "C" bool fn_02438b0c(void* p) { return false; }

extern "C" bool fn_02438b14(void* p) { return false; }

extern "C" bool fn_02438b1c(void* p) { return true; }

extern "C" void* fn_02438b28(void*, void*) { return 0; }

extern "C" int fn_02438b30(const void*) { return 0; }

extern "C" bool fn_02438b38(void* p) { return true; }

extern "C" void* fn_02438b40(const void*) { return 0; }

extern "C" bool fn_02438b48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02438b5c(void*) {}

extern "C" void* fn_02438b60(const void*, unsigned int) { return 0; }

extern "C" bool fn_02438cf8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489210, data_1048920c, data_100b4bac, Pointer,
                            data_10487130, data_10487158, data_100b4b9c, Pointer, data_10485ed4,
                            data_10486d3c, data_100b4b8c, Pointer, data_10485ed0, data_10486d38,
                            data_100b4b7c);

extern "C" bool fn_02438d00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02438dfc() {}

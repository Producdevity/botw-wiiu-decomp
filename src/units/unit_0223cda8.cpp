#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021108f0(void* object, unsigned flags);

extern "C" void fn_0223ca08(void* object, unsigned flags) {
    teardown::destroy<fn_021108f0, 0, 0>(object, flags);
}

extern "C" unsigned fn_0223cbf4(void* p) { return *(unsigned*)(*(char**)((char*)p + 68) + 0); }

extern "C" unsigned fn_0223cc00(void* p) { return *(unsigned*)(*(char**)((char*)p + 72) + 0); }

extern "C" bool fn_0223cdfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223ce08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223ce14(void* p) { return false; }

extern "C" bool fn_0223ce1c(void* p) { return false; }

extern "C" bool fn_0223ce24(void* p) { return true; }

extern "C" bool fn_0223ce2c(void* p) { return false; }

extern "C" bool fn_0223ce34(void* p) { return false; }

extern "C" bool fn_0223ce3c(void* p) { return true; }

extern "C" void* fn_0223ce48(void*, void*) { return 0; }

extern "C" int fn_0223ce50(const void*) { return 0; }

extern "C" bool fn_0223ce58(void* p) { return true; }

extern "C" void* fn_0223ce60(const void*) { return 0; }

extern "C" bool fn_0223ce68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223ce7c(void*) {}

extern "C" void* fn_0223ce80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223ce88(void*, const void*) { return true; }

extern "C" const float data_1005ee80;

extern "C" float fn_0223ce90(void* p) { return data_1005ee80; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488f60, data_10488f5c, data_1005ee1c, Pointer,
                            data_10487958, data_10487954, data_1005ee0c, Pointer, data_10485ed4,
                            data_10486d3c, data_1005edfc, Pointer, data_10485ed0, data_10486d38,
                            data_1005edec);

extern "C" bool fn_0223ce9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023657cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02365810(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02365854(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02365898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023658a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023658b0(void* p) { return false; }

extern "C" bool fn_023658b8(void* p) { return false; }

extern "C" bool fn_023658c0(void* p) { return true; }

extern "C" bool fn_023658c8(void* p) { return false; }

extern "C" bool fn_023658d0(void* p) { return false; }

extern "C" bool fn_023658d8(void* p) { return true; }

extern "C" void* fn_023658e4(void*, void*) { return 0; }

extern "C" int fn_023658ec(const void*) { return 0; }

extern "C" bool fn_023658f4(void* p) { return true; }

extern "C" void* fn_023658fc(const void*) { return 0; }

extern "C" bool fn_02365904(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02365918(void*) {}

extern "C" void* fn_0236591c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02365dd4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a150, data_1048a14c, data_1008ffec, Pointer,
                            data_10487144, data_10487148, data_1008ffdc, Pointer, data_10485ed4,
                            data_10486d3c, data_1008ffcc, Pointer, data_10485ed0, data_10486d38,
                            data_1008ffbc);

extern "C" bool fn_02365ddc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022ffa0c(void* object, unsigned flags);

extern "C" void fn_02086f38(void* object, unsigned flags) {
    teardown::destroy<fn_022ffa0c, 0, 0>(object, flags);
}

extern "C" void fn_022ffe10(void* context, void* member);

extern "C" int fn_020875b4(void* context, void* member) {
    fn_022ffe10(context, member);
    return 0;
}

extern "C" bool fn_0208762c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02087670(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0208767c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02087688(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02087694(void* p) { return false; }

extern "C" bool fn_0208769c(void* p) { return false; }

extern "C" bool fn_020876a4(void* p) { return true; }

extern "C" bool fn_020876ac(void* p) { return false; }

extern "C" bool fn_020876b4(void* p) { return false; }

extern "C" bool fn_020876bc(void* p) { return true; }

extern "C" void* fn_020876c8(void*, void*) { return 0; }

extern "C" int fn_020876d0(const void*) { return 0; }

extern "C" bool fn_020876d8(void* p) { return true; }

extern "C" void* fn_020876e0(const void*) { return 0; }

extern "C" bool fn_020876e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020876fc(void*) {}

extern "C" void* fn_02087700(const void*, unsigned int) { return 0; }

extern "C" bool fn_02087898(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104870b4, data_104870b0, data_10010158, Pointer,
                            data_104870a8, data_104870a4, data_10010148, Pointer, data_10485ed4,
                            data_10486d3c, data_10010138, Pointer, data_10485ed0, data_10486d38,
                            data_10010128);

extern "C" bool fn_020878a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

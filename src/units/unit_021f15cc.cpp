#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f09f8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021f0a4c(void* p) { return true; }

extern "C" void fn_021f0a54(void* p) { *((unsigned char*)p + 56) = 0; }

extern "C" void fn_021f14dc(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 512);
    out[1] = *(const float*)(q + 528);
    out[2] = *(const float*)(q + 544);
}

extern "C" bool fn_021f17f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021f1838(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f1844(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f1850(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f185c(void* p) { return false; }

extern "C" bool fn_021f1864(void* p) { return false; }

extern "C" bool fn_021f186c(void* p) { return true; }

extern "C" bool fn_021f1874(void* p) { return false; }

extern "C" bool fn_021f187c(void* p) { return false; }

extern "C" bool fn_021f1884(void* p) { return true; }

extern "C" void* fn_021f1890(void*, void*) { return 0; }

extern "C" int fn_021f1898(const void*) { return 0; }

extern "C" bool fn_021f18a0(void* p) { return true; }

extern "C" void* fn_021f18a8(const void*) { return 0; }

extern "C" bool fn_021f18b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f18c4(void*) {}

extern "C" void* fn_021f18c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f1a60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048894c, data_10488948, data_1004e3f0, Token,
                            data_10485ed4, data_10486d3c, data_1004e3e0, Token, data_10485ed0,
                            data_10486d38, data_1004e3d0);

extern "C" bool fn_021f1a68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

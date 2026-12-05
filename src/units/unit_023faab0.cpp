#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023fab04(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023fab48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023fab54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023fab60(void* p) { return false; }

extern "C" bool fn_023fab68(void* p) { return false; }

extern "C" bool fn_023fab70(void* p) { return true; }

extern "C" bool fn_023fab78(void* p) { return true; }

extern "C" bool fn_023fab80(void* p) { return false; }

extern "C" bool fn_023fab88(void* p) { return false; }

extern "C" bool fn_023fab90(void* p) { return true; }

extern "C" void* fn_023fab9c(void*, void*) { return 0; }

extern "C" int fn_023faba4(const void*) { return 0; }

extern "C" bool fn_023fabac(void* p) { return true; }

extern "C" void* fn_023fabb4(const void*) { return 0; }

extern "C" bool fn_023fabbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023fabd0(void*) {}

extern "C" void* fn_023fabd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023fad6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f38, data_10487f3c, data_100a9644, Token,
                            data_10485ed4, data_10486d3c, data_100a960c, Token, data_10485ed0,
                            data_10486d38, data_100a95fc);

extern "C" bool fn_023fad74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_023fae30(const unsigned char*) { return false; }

extern "C" bool fn_023fae38(void* p) { return true; }

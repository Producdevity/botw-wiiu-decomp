#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234d800(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0234d854(void* p) { return true; }

extern "C" void fn_0234d85c(void* p) { *((unsigned char*)p + 32) = 0; }

extern "C" bool fn_0234e094(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0234e0d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0234e11c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234e128(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234e134(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234e140(void* p) { return false; }

extern "C" bool fn_0234e148(void* p) { return false; }

extern "C" bool fn_0234e150(void* p) { return true; }

extern "C" bool fn_0234e158(void* p) { return false; }

extern "C" bool fn_0234e160(void* p) { return false; }

extern "C" bool fn_0234e168(void* p) { return true; }

extern "C" void* fn_0234e174(void*, void*) { return 0; }

extern "C" int fn_0234e17c(const void*) { return 0; }

extern "C" bool fn_0234e184(void* p) { return true; }

extern "C" void* fn_0234e18c(const void*) { return 0; }

extern "C" bool fn_0234e194(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234e1a8(void*) {}

extern "C" void* fn_0234e1ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234e4d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a004, data_1048a008, data_1008c398, Token,
                            data_10485ed4, data_10486d3c, data_1008c388, Token, data_10485ed0,
                            data_10486d38, data_1008c378);

extern "C" bool fn_0234e4dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

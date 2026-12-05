#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0236fffc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023701a4(void* p) { return true; }

extern "C" bool fn_023707d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02370818(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0237085c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02370868(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02370874(void* p) { return false; }

extern "C" bool fn_0237087c(void* p) { return false; }

extern "C" bool fn_02370884(void* p) { return true; }

extern "C" bool fn_0237088c(void* p) { return false; }

extern "C" bool fn_02370894(void* p) { return false; }

extern "C" bool fn_0237089c(void* p) { return true; }

extern "C" void* fn_023708a8(void*, void*) { return 0; }

extern "C" int fn_023708b0(const void*) { return 0; }

extern "C" bool fn_023708b8(void* p) { return true; }

extern "C" void* fn_023708c0(const void*) { return 0; }

extern "C" bool fn_023708c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023708dc(void*) {}

extern "C" void* fn_023708e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02370c08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487374, data_10487378, data_10091cf8, Token,
                            data_10485ed4, data_10486d3c, data_10091ce8, Token, data_10485ed0,
                            data_10486d38, data_10091cd8);

extern "C" bool fn_02370c10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

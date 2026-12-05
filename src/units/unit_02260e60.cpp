#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0226016c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02260a94(void* p) { return true; }

extern "C" bool fn_02261074(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022610b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022610c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022610d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022610dc(void* p) { return false; }

extern "C" bool fn_022610e4(void* p) { return false; }

extern "C" bool fn_022610f4(void* p) { return false; }

extern "C" bool fn_022610fc(void* p) { return false; }

extern "C" bool fn_02261104(void* p) { return true; }

extern "C" void* fn_02261110(void*, void*) { return 0; }

extern "C" int fn_02261118(const void*) { return 0; }

extern "C" bool fn_02261120(void* p) { return true; }

extern "C" void* fn_02261128(const void*) { return 0; }

extern "C" bool fn_02261130(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02261144(void*) {}

extern "C" void* fn_02261148(const void*, unsigned int) { return 0; }

extern "C" bool fn_02261494(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489178, data_1048917c, data_10065590, Token,
                            data_10485ed4, data_10486d3c, data_10065580, Token, data_10485ed0,
                            data_10486d38, data_10065570);

extern "C" bool fn_0226149c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

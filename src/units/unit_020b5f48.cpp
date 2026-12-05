#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b50b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020b510c(void* p) { return true; }

extern "C" bool fn_020b5a44(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_020b5a88(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_020b5acc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b5ad8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b5ae4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b5af0(void* p) { return false; }

extern "C" bool fn_020b5af8(void* p) { return false; }

extern "C" bool fn_020b5b00(void* p) { return true; }

extern "C" bool fn_020b5b08(void* p) { return false; }

extern "C" bool fn_020b5b10(void* p) { return false; }

extern "C" bool fn_020b5b18(void* p) { return true; }

extern "C" void* fn_020b5b24(void*, void*) { return 0; }

extern "C" int fn_020b5b2c(const void*) { return 0; }

extern "C" bool fn_020b5b34(void* p) { return true; }

extern "C" void* fn_020b5b3c(const void*) { return 0; }

extern "C" bool fn_020b5b44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b5b58(void*) {}

extern "C" void* fn_020b5b5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b5e84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104872ac, data_104872b0, data_10015400, Token,
                            data_10485ed4, data_10486d3c, data_100153f0, Token, data_10485ed0,
                            data_10486d38, data_100153e0);

extern "C" bool fn_020b5e8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

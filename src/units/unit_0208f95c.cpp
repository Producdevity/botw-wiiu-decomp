#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0208df7c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0208f9b0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0208f9f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0208fa00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0208fa0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0208fa18(void* p) { return false; }

extern "C" bool fn_0208fa20(void* p) { return false; }

extern "C" bool fn_0208fa28(void* p) { return true; }

extern "C" bool fn_0208fa30(void* p) { return true; }

extern "C" bool fn_0208fa38(void* p) { return false; }

extern "C" bool fn_0208fa40(void* p) { return false; }

extern "C" bool fn_0208fa48(void* p) { return true; }

extern "C" void* fn_0208fa54(void*, void*) { return 0; }

extern "C" int fn_0208fa5c(const void*) { return 0; }

extern "C" bool fn_0208fa64(void* p) { return true; }

extern "C" void* fn_0208fa6c(const void*) { return 0; }

extern "C" bool fn_0208fa74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0208fa88(void*) {}

extern "C" void* fn_0208fa8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0208fc24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487138, data_10487134, data_10011300, Token,
                            data_10485ed4, data_10486d3c, data_100112f0, Token, data_10485ed0,
                            data_10486d38, data_100112e0);

extern "C" bool fn_0208fc2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02315a24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02315a78(void*, void*) { return true; }

extern "C" bool fn_0231611c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02316160(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231616c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02316178(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02316184(void*) { return false; }

extern "C" bool fn_0231618c(void*) { return false; }

extern "C" bool fn_02316194(void* p) { return true; }

extern "C" void fn_0231619c(void*) {}

extern "C" bool fn_023161a0(void* p) { return false; }

extern "C" bool fn_023161a8(void* p) { return false; }

extern "C" bool fn_023161b0(void*) { return true; }

extern "C" void fn_023161b8(void*) {}

extern "C" void* fn_023161bc(void*, void*) { return 0; }

extern "C" int fn_023161c4(const void*) { return 0; }

extern "C" bool fn_023161cc(void*, void*, void*) { return true; }

extern "C" void* fn_023161d4(const void*) { return 0; }

extern "C" bool fn_023161dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023161f0(void*) {}

extern "C" void* fn_023161f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231638c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d08, data_10489d0c, data_10083608, Token,
                            data_10485ed4, data_10486d3c, data_100835f8, Token, data_10485ed0,
                            data_10486d38, data_100835e8);

extern "C" bool fn_02316394(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
